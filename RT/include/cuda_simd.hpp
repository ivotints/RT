#pragma once

#ifdef __CUDACC__
	#define CUDACC
	#define CUDA_DEVICE __device__
	#define CUDA_HOST __host__
#else
	#define CUDA_DEVICE
	#define CUDA_HOST
#endif

#ifdef __SSE4_1__
	#define SSE4_1
	#include <smmintrin.h>
	#pragma message("SSE4.1 block enabled")	
// #elif defined (__AVX2__)
// 	#define AVX2
// 	#include <immintrin.h>
// 	#pragma message("AVX2 block enabled")	
#else
	#define CPU
#endif
