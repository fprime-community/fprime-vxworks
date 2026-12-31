#ifndef MEMUTILS_H
#define MEMUTILS_H

#include <vxWorks.h>

#ifdef __cplusplus
extern "C" {
#endif

STATUS appMemUsageGet
    (
    UINT64 *    pTotal,
    UINT64 *    pUsed,
    UINT64 *    pAvailable
    );

STATUS appMemShow (void);

#ifdef __cplusplus
}
#endif

#endif /* MEMUTILS_H */
