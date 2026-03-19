// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

// Keep SIMD hints portable: when OpenMP is disabled the pragmas vanish and the
// code still builds and runs exactly as before.
#if defined(_OPENMP)
#define AP_PRAGMA(value) _Pragma(#value)
#define AP_OMP_SIMD AP_PRAGMA(omp simd)
#define AP_OMP_SIMD_REDUCTION_PLUS(var) AP_PRAGMA(omp simd reduction(+:var))
#else
#define AP_OMP_SIMD
#define AP_OMP_SIMD_REDUCTION_PLUS(var)
#endif
