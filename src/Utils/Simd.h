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
