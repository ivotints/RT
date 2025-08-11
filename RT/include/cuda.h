#pragma once

// #ifdef __CUDACC__
//     // Compiling with nvcc, so __host__ and __device__ are defined properly
// #else
//     // Compiling with normal C++ compiler, define them empty so code compiles
//     #define __host__
//     #define __device__
// #endif

// #ifdef __CUDACC__
//     #define HD __host__ __device__
// #else
//     #define HD
// #endif

#ifdef __CUDACC__
  #define CUDA_DEVICE __device__
#else
  #define CUDA_DEVICE
#endif