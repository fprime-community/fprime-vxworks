#ifndef MEMUTILS_H
#define MEMUTILS_H

#include <vxWorks.h>

STATUS appMemUsageGet
    (
    UINT64 *    pTotal,
    UINT64 *    pUsed,
    UINT64 *    pAvailable
    );

#endif /* MEMUTILS_H */