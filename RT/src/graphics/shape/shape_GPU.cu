#include <cuda_runtime.h>
#include "logger.hpp"
#include "shape.hpp"

__global__ void cuTransfom(Vector4* d_vertices, Matrix4* d_transform, size_t n) {
	int i = blockIdx.x * blockDim.x + threadIdx.x;
	if (i < n) {
		d_vertices[i] = d_vertices[i].mul_cu(*d_transform);  // use CUDA member function
	}
}

void Shape::cuTransfomLuncher(std::vector<Vector4>* p_vertices, Matrix4* p_transform) {
	// выделяем память на GPU
	std::size_t size = p_vertices->size();
	Vector4* d_vertices;
	cudaMalloc(&d_vertices, size * sizeof(Vector4));
	// malloc(): smallbin double linked list corrupted
	// Aborted (core dumped)
	// копируем из CPU в GPU
	cudaMemcpy(d_vertices, p_vertices->data(),
			   size * sizeof(Vector4),
			   cudaMemcpyHostToDevice);

	Matrix4* d_transform;
	cudaMalloc(&d_transform, sizeof(Matrix4));
	// копируем из CPU в GPU
	cudaMemcpy(d_transform, p_transform,
			   sizeof(Matrix4),
			   cudaMemcpyHostToDevice);

	// запускаем ядро
	Logger::log(DEBUG, "CUDA launch", "cuTransfomLuncher");
	cuTransfom<<<(size + 255) / 256, 256>>>(d_vertices, d_transform, size);
	cudaError_t err = cudaDeviceSynchronize();
	if (err != cudaSuccess) {
		Logger::log(ERROR, "CUDA cudaDeviceSynchronize", cudaGetErrorString(err));
	}

	// копируем обратно из GPU в CPU
	cudaMemcpy(p_vertices->data(), d_vertices,
			   size * sizeof(Vector4),
			   cudaMemcpyDeviceToHost);

	// освобождаем память на GPU
	cudaFree(d_vertices);
	cudaFree(d_transform);
}
