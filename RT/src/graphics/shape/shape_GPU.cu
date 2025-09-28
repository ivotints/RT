#include <cuda_runtime.h>
#include "logger.hpp"
#include "shape.hpp"

__global__ void cuTransfom(glsl::mat4* d_transform, glsl::vec4* d_vertices, size_t n) {
	int i = blockIdx.x * blockDim.x + threadIdx.x;
	if (i < n) {
		d_vertices[i] = (*d_transform)*(d_vertices[i]);  // use CUDA member function
	}
}

void Shape::cuTransfomLuncher(glsl::mat4* p_transform, std::vector<glsl::vec4>* p_vertices) {
	// выделяем память на GPU
	std::size_t size = p_vertices->size();
	glsl::vec4* d_vertices;
	cudaMalloc(&d_vertices, size * sizeof(glsl::vec4));
	// malloc(): smallbin double linked list corrupted
	// Aborted (core dumped)
	// копируем из CPU в GPU
	cudaMemcpy(d_vertices, p_vertices->data(),
			   size * sizeof(glsl::vec4),
			   cudaMemcpyHostToDevice);

	glsl::mat4* d_transform;
	cudaMalloc(&d_transform, sizeof(glsl::mat4));
	// копируем из CPU в GPU
	cudaMemcpy(d_transform, p_transform,
			   sizeof(glsl::mat4),
			   cudaMemcpyHostToDevice);

	// запускаем ядро
	Logger::log(DEBUG, "CUDA launch", "cuTransfomLuncher");
	cuTransfom<<<(size + 255) / 256, 256>>>(d_transform, d_vertices, size);
	cudaError_t err = cudaDeviceSynchronize();
	if (err != cudaSuccess) {
		Logger::log(ERROR, "CUDA cudaDeviceSynchronize", cudaGetErrorString(err));
	}

	// копируем обратно из GPU в CPU
	cudaMemcpy(p_vertices->data(), d_vertices,
			   size * sizeof(glsl::vec4),
			   cudaMemcpyDeviceToHost);

	// освобождаем память на GPU
	cudaFree(d_vertices);
	cudaFree(d_transform);
}
