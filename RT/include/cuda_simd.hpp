#pragma once

#ifdef __CUDACC__
	#define CUDACC
	#define CUDA_DEVICE __device__
	#define CUDA_HOST __host__
	#pragma message("CUDA block enabled")
#elif __has_include(<cuda_runtime.h>)
	#define CUDACC
	#include <cuda_runtime.h>
	#define CUDA_DEVICE __device__
	#define CUDA_HOST __host__
	#define CUDA_AVAILABLE_AT_COMPILE_TIME
    #pragma message("CUDA headers are available.")
#else
	#define CUDA_DEVICE
	#define CUDA_HOST
#endif

#ifdef __SSE4_1__
	#define SSE4_1
	#include <smmintrin.h>
	#pragma message("SSE4.1 block enabled")	
#else
	#define CPU
#endif
