#pragma once

#ifdef __CUDACC__
	#include <cuda_runtime.h>
	#define CUDA_DEVICE __device__ constexpr
	#pragma message("CUDA block enabled")
#else
	#define CUDA_DEVICE inline
	#pragma message("CUDA block disabled")
	#ifdef __SSE4_1__
		#define SSE4_1
		#pragma message("SSE4.1 block enabled")
		#include <smmintrin.h>
	#else
		#pragma message("SSE4.1 block disabled")
	#endif
#endif
