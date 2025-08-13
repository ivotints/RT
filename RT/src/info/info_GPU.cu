#include <cuda_runtime.h>
#include "info.h"
#include "cuda_avx2_sse41.h"

// CUDA_HOST
void printCUDAInfo() {
	int deviceCount = 0;
	cudaError_t err = cudaGetDeviceCount(&deviceCount);

	if (err != cudaSuccess) {
		std::cerr << RED << "[ERROR]" << RESET << cudaGetErrorString(err) << std::endl;
		return;
	}

	std::cout << GRN << "[INFO]" << RESET << " 🛸 Using AVX2 instructions" << std::endl;
	std::cout << "CUDA devices found: " << deviceCount << std::endl;

	for (int dev = 0; dev < deviceCount; ++dev) {
		cudaDeviceProp prop;
		cudaGetDeviceProperties(&prop, dev);

		std::cout << "Device " << dev << ": " << prop.name << std::endl;
		std::cout << "\tCompute capability: " << prop.major << "." << prop.minor << std::endl;
		std::cout << "\tTotal global memory: " << (prop.totalGlobalMem / (1024 * 1024)) << " MB\n";
		std::cout << "\tShared memory per block: " << (prop.sharedMemPerBlock / 1024) << " KB\n";
		std::cout << "\tRegisters per block: " << prop.regsPerBlock << std::endl;
		std::cout << "\tWarp size: " << prop.warpSize << std::endl;
		std::cout << "\tMax threads per block: " << prop.maxThreadsPerBlock << std::endl;
		std::cout << "\tMultiprocessors: " << prop.multiProcessorCount << std::endl;
		std::cout << "\tClock rate: " << (prop.clockRate / 1000) << " MHz\n";
		std::cout << "\tMemory clock rate: " << (prop.memoryClockRate / 1000) << " MHz\n";
		std::cout << "\tMemory bus width: " << prop.memoryBusWidth << " bits\n";
		std::cout << "\tL2 cache size: " << prop.l2CacheSize / 1024 << " KB\n";
	}
}
