#include <iostream>
#include "vector3.hpp"

// CUDA kernel to add two arrays of Vector3
__global__ void add_vectors_kernel(const Vector3* a, const Vector3* b, Vector3* c, int n) {
	int i = blockIdx.x * blockDim.x + threadIdx.x;
	if (i < n) {
		c[i] = a[i].add_cu(b[i]);  // use your CUDA member function
	}
}

void launch_add_vectors(Vector3* h_a, Vector3* h_b, Vector3* h_c, int n) {

    // Указатели на память на устройстве (GPU)
    Vector3* d_a;
    Vector3* d_b;
    Vector3* d_c;

    size_t size = n * sizeof(Vector3);

    //	Вызов CUDA API (выполняется на хосте)
    //	Выделение памяти на GPU
    cudaMalloc(&d_a, size);
    cudaMalloc(&d_b, size);
    cudaMalloc(&d_c, size);
    //	Копирование данных с хоста на устройство
    cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice);

    //	Настройка параметров запуска ядра
    int threadsPerBlock = 256;
    int blocksPerGrid = (n + threadsPerBlock - 1) / threadsPerBlock;

	std::cout << GRN << "[INFO]" << RESET << "call add_vectors_kernel" << std::endl;

    add_vectors_kernel<<<blocksPerGrid, threadsPerBlock>>>(d_a, d_b, d_c, n);
    cudaDeviceSynchronize();

	//	Вызов CUDA API (выполняется на хосте)
    //	Копирование результата обратно с устройства на хост
    cudaMemcpy(h_c, d_c, size, cudaMemcpyDeviceToHost);
    //	Освобождение памяти на GPU
    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);
}
