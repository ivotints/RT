#pragma once

#ifdef __CUDACC__
	#include <cuda_runtime.h>
	#define CUDA_DEVICE __device__
	#define CUDA_HOST __host__
	#pragma message("CUDA block enabled")
#else
	#define CUDA_DEVICE
	#define CUDA_HOST
	#pragma message("no CUDA")
	#ifdef __SSE4_1__
		#pragma message("SSE4.1 block enabled")
		#define SSE4_1
		#include <smmintrin.h>
	#else
		#pragma message("SSE4.1 block disabled")
	#endif
#endif
