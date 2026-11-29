#include "mss.h"

#if defined(__GNUC__) && (defined(__i386__) || defined(__x86_64__))
#include <cpuid.h>
#endif

U32 AILCALL MSS_MMX_available(void)
{
#if defined(__x86_64__)
    return 1;
#elif defined(__GNUC__) && defined(__i386__)
    unsigned int eax, ebx, ecx, edx;
    if (!__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
        return 0;
    }
    return (edx & (1 << 23)) ? 1 : 0;
#else
    return 1;
#endif
}