/*
 * kProxHeapPartId lives in a Wind River PRIVATE header. It is needed to
 * subtract the kernel proximity heap's internal free space in
 * appMemUsageGet() below; there is no public API that exposes it.
 *
 * PORTABILITY: private APIs carry no cross-release compatibility
 * guarantee. If a future VxWorks upgrade moves or removes this symbol,
 * drop the kProxHeapPartId block in appMemUsageGet() -- the proximity
 * heap's 16 MB is still accounted for via the page pool, so the only
 * loss is that its unused slack gets reported as "used".
 */
#include <private/memPartLibP.h>
#include <adrSpaceLib.h>        /* adrSpaceInfoGet(), ADR_SPACE_INFO    */
#include <memLib.h>             /* memPartInfoGet(), memSysPartId       */
#include "MemUtils.h"           /* checks declarations against definitions  */

/******************************************************************************
*
* appMemUsageGet - obtain system-wide memory usage as byte counts
*
* This routine reports VxWorks memory usage as three 64-bit byte counts
* suitable for human display or telemetry.
*
* The accounting is anchored on the global RAM physical page pool, which is
* built at boot from the /memory nodes in the device tree (less the DMA32
* and ED&R persistent-memory carve-outs). The pool total is FIXED for the
* life of the boot, which is what makes it usable as a resource denominator:
* heap growth moves pages from free to allocated but never changes the total.
*
* Values returned, any of which may be NULL if not wanted:
*
* \is
* \i <pTotal>
* Total RAM under VxWorks management. Constant across the boot.
* \i <pUsed>
* Memory actually consumed: the kernel image, page tables, the DMA32 and
* persistent-memory carve-outs, the kernel proximity heap and the kernel
* common heap -- less whatever is still free INSIDE those two heaps. The
* subtraction matters: the page pool charges a heap for every page it has
* been handed, so without it a freshly grown heap would read as fully
* consumed when most of it is still available to malloc().
* \i <pAvailable>
* Memory still obtainable, i.e. <pTotal> - <pUsed>. This counts both
* unhanded pool pages and the free space inside the existing heaps, so it
* reflects the true remaining margin rather than only the unmapped pages.
* \ie
*
* By construction <pUsed> + <pAvailable> == <pTotal>.
*
* NOTE: this is a sampled snapshot, not an atomic one. The three underlying
* queries each take their own lock, so a concurrent allocation can shift the
* values slightly between them. The counts are for monitoring, not for
* enforcing hard allocation limits.
*
* RETURNS: OK, or ERROR if the memory information could not be obtained.
*
* ERRNO: N/A
*/

STATUS appMemUsageGet
    (
    UINT64 *    pTotal,         /* where to return total bytes, or NULL     */
    UINT64 *    pUsed,          /* where to return used bytes, or NULL      */
    UINT64 *    pAvailable      /* where to return available bytes, or NULL */
    )
    {
    ADR_SPACE_INFO      asInfo;
    MEM_PART_STATS      heapStats;
    UINT64              total;
    UINT64              used;
    UINT64              heapFree = 0;

    /* physical page pool: the fixed denominator */

    if (adrSpaceInfoGet (&asInfo) != OK)
        {
        return (ERROR);
        }

    total = (UINT64) asInfo.physTotalPages * (UINT64) asInfo.physAllocUnit;

    /* every page the OS has handed out, heaps charged in full */

    used  = (UINT64) (asInfo.physTotalPages - asInfo.physFreePages) *
            (UINT64) asInfo.physAllocUnit;

    /*
     * Give back the space still free inside the two kernel heaps. Those
     * bytes are charged to <used> by the pool above but are genuinely
     * available to the next allocation.
     */

    if (memPartInfoGet (memSysPartId, &heapStats) == OK)
        {
        heapFree += (UINT64) heapStats.numBytesFree;
        }

    /*
     * Kernel proximity heap. On this configuration (MMU enabled, not
     * MPU_RTP) it is a partition distinct from the common heap above; in
     * MMU-less/MPU_RTP builds the two IDs are the same object and this
     * would double-count, hence the guard.
     */

    if (kProxHeapPartId != memSysPartId)
        {
        if (memPartInfoGet (kProxHeapPartId, &heapStats) == OK)
            {
            heapFree += (UINT64) heapStats.numBytesFree;
            }
        }

    /* clamp: keeps the used + available == total invariant under skew */

    if (heapFree > used)
        {
        heapFree = used;
        }

    used -= heapFree;

    if (pTotal != NULL)
        {
        *pTotal = total;
        }

    if (pUsed != NULL)
        {
        *pUsed = used;
        }

    if (pAvailable != NULL)
        {
        *pAvailable = total - used;
        }

    return (OK);
    }

/******************************************************************************
*
* appMemShow - print system-wide memory usage in human readable form
*
* This routine prints the values reported by appMemUsageGet() in MB, with
* the consumed fraction as a percentage. It is intended for interactive use
* from the kernel shell:
*
* \cs
*     -> appMemShow
* \ce
*
* Sizes are shown in MB (1048576 bytes) to one decimal place.
*
* IMPLEMENTATION: all arithmetic and formatting here is integer-only. The
* kernel banner code (usrBanner.c) takes the same approach, and the project
* does not configure INCLUDE_FLOATING_POINT, so %f is not relied upon and
* no floating point is used in kernel context. Byte counts are cast to
* unsigned long long at the call so %llu is correct whether UINT64 maps to
* unsigned long (as on this RISC-V LP64 target) or unsigned long long.
*
* RETURNS: OK, or ERROR if the memory information could not be obtained.
*
* ERRNO: N/A
*/

STATUS appMemShow (void)
    {
    UINT64      total;
    UINT64      used;
    UINT64      avail;
    UINT64      pctTenths;

    if (appMemUsageGet (&total, &used, &avail) != OK)
        {
        (void) printf ("appMemShow: unable to obtain memory information\n");
        return (ERROR);
        }

    /* used percentage in tenths of a percent, integer math, rounded */

    pctTenths = (total != 0) ?
                (((used * (UINT64) 2000) / total) + 1) / (UINT64) 2 : 0;

    (void) printf ("\n");
    (void) printf ("  VxWorks Memory Usage\n");
    (void) printf ("  --------------------\n");

    (void) printf ("  Total:      %6llu.%llu MB  (%llu bytes)\n",
                   (unsigned long long) (total >> 20),
                   (unsigned long long) (((total & 0xfffffULL) * 10ULL) >> 20),
                   (unsigned long long) total);

    (void) printf ("  Used:       %6llu.%llu MB  (%llu bytes)  %llu.%llu%%\n",
                   (unsigned long long) (used >> 20),
                   (unsigned long long) (((used & 0xfffffULL) * 10ULL) >> 20),
                   (unsigned long long) used,
                   (unsigned long long) (pctTenths / 10ULL),
                   (unsigned long long) (pctTenths % 10ULL));

    (void) printf ("  Available:  %6llu.%llu MB  (%llu bytes)\n",
                   (unsigned long long) (avail >> 20),
                   (unsigned long long) (((avail & 0xfffffULL) * 10ULL) >> 20),
                   (unsigned long long) avail);

    (void) printf ("\n");

    return (OK);
    }
