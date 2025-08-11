#include "process.h"
#include <cuda_runtime.h>

// __global__ void kernel(int* data, int size) {
//     int idx = threadIdx.x + blockIdx.x * blockDim.x;
//     if (idx < size) data[idx] *= 2;
// }

// Простая CUDA функция для примера
__global__ void kernelFunc(int *data) {
    int idx = threadIdx.x + blockIdx.x * blockDim.x;
    data[idx] *= 2;
}

void processData(int* data, int size) {
    // GPU allocate, copy, kernel launch
    int threadsPerBlock = 256;
    int blocks = (size + threadsPerBlock - 1) / threadsPerBlock;
    kernelFunc<<<blocks, threadsPerBlock>>>(data);
    cudaDeviceSynchronize();
}
