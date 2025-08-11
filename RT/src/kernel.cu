#include <cuda_runtime.h>

// Простая CUDA функция для примера
__global__ void kernelFunc(int *data) {
    int idx = threadIdx.x + blockIdx.x * blockDim.x;
    data[idx] = idx;
}

// Хостовая обёртка для вызова CUDA kernel
void launchKernel(int *data, int size) {
    int threadsPerBlock = 256;
    int blocks = (size + threadsPerBlock - 1) / threadsPerBlock;
    kernelFunc<<<blocks, threadsPerBlock>>>(data);
    cudaDeviceSynchronize();
}
