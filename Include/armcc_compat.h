#ifndef ARMCC_COMPAT_H
#define ARMCC_COMPAT_H

/*
 * ARMCC-to-GCC compatibility layer
 *
 * This header maps ARMCC-specific pragmas and keywords to their GCC/Clang
 * equivalents so the codebase can be built with free toolchains instead of
 * requiring the proprietary ARM RealView Compilation Tools (ARMCC).
 */

#if defined(__GNUC__) || defined(__clang__)

    /* ARMCC: #pragma no_inline  ->  GCC: __attribute__((noinline)) */
    #define ARMCC_NO_INLINE __attribute__((noinline))

    /* ARMCC: #pragma inline  ->  GCC: __attribute__((always_inline)) */
    #define ARMCC_INLINE __attribute__((always_inline)) inline

    /* ARMCC: #pragma push / #pragma pop  ->  no-op in GCC */
    #define ARMCC_PRAGMA_PUSH
    #define ARMCC_PRAGMA_POP

    /* ARMCC: __weak  ->  GCC: __attribute__((weak)) */
    #ifndef __weak
    #define __weak __attribute__((weak))
    #endif

#else
    /* ARMCC native: use the ARMCC forms directly */
    #define ARMCC_NO_INLINE
    #define ARMCC_INLINE inline
    #define ARMCC_PRAGMA_PUSH
    #define ARMCC_PRAGMA_POP
#endif

#endif /* ARMCC_COMPAT_H */
