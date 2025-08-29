#include <cstdlib>
#include <iostream>
#include "rt.hpp"
#include "object.hpp"
#include "vector3.hpp"
#include "vector4.hpp"
#include "matrix4.hpp"
#include "process.hpp"
#include "info.hpp"
#include "cuda_simd.hpp"

int main(int argc, char* argv[])
{
	if (argc <= 1)
	{
		Logger::log(ERROR, "Required an argument (.rt file)");
		return EXIT_FAILURE;
	}
 
	// DEBUG, INFO, WARNING, ERROR, CRITICAL
	Logger::log(DEBUG, "DEBUG message");
	Logger::log(INFO, "INFO message");
	Logger::log(WARNING, "WARNING message");
	Logger::log(ERROR, "ERROR message");
	Logger::log(CRITICAL, "CRITICAL message");

	#ifdef CUDACC
		printCUDAInfo();
	#else
		std::cout << GRN << "[INFO]" << RESET << " 🚧 No CUDA support" << std::endl;
	#endif
	printSIMDInfo();

	Vertex v1(1.111f, 2.222f, 3.333f);
	Vertex v2(2.222f, 1.111f, 3.333f);
	Vertex v3(3.333f, 2.222f, 1.111f);
	VertexTexture vt1(1.999f, 2.888f, 3.777f);
	VertexTexture vt2(vt1);
	VertexTexture vt3;
	vt3 = vt2;
	VectorNormal vn1(1, 2, 3);
	VectorNormal vn2, vn3(vn1);
	vn2 = vn3;

	// Face f1(&v1, &vt1, &vn1, &v2, &vt2, &vn2, &v3, &vt3, &vn3);
	// Face f1(&v1, &v2, &v3);
	Face f1;

	std::cout << "Face: " << f1;
	std::cout << "Vertex: " << v1 << ";" << std::endl;
	std::cout << "VertexTexture: " << vt2 << ";" << std::endl;
	std::cout << "VectorNormal: " << vn2 << ";" << std::endl;

	std::cout << "Processing: " << argv[1] << " ..." << std::endl;

	Vector3 vec3_a(1.f, 2.f, 3.f);
	Vector3 vec3_b(2.f, 1.f, 3.f);
	Vector3 vec3_c = vec3_a.cross(vec3_b);
	std::cout << "Vector3 (c): " << vec3_c << std::endl;
	std::cout << "Vector3 (*): " << vec3_c * 1.5f << std::endl;
	Vector4 vec4(1.f, 2.f, 3.f, 4.f);
	std::cout << "Vector4: " << vec4 << std::endl;
	std::cout << "Vector4 (*): " << vec4 * 1.175f << std::endl;

	Vector4 vec4_a(1.f, 2.f, 3.f, 4.f);
	Vector4 vec4_b(1.f, 1.f, 1.f, 1.f);
	std::cout << "v4 a: " << vec4_a << std::endl;
	std::cout << "v4 b: " << vec4_b << std::endl;
	std::cout << "dot: " << vec4_a.dot(vec4_b) << std::endl;

	Matrix4 m4(1);
	std::cout << "matrix: " << m4 << std::endl;


	// int deviceCount = 0;
	// cudaGetDeviceCount(&deviceCount);
	// std::cout << "CUDA devices found: " << deviceCount << std::endl;

	// const int size = 512;
	// int *d_data;

	// // Выделяем память на GPU
	// cudaMalloc(&d_data, size * sizeof(int));

	// // Запускаем kernel через функцию-обёртку
	// launchKernel(d_data, size);

	// // Освобождаем память
	// cudaFree(d_data);

	// std::cout << "Kernel launched successfully.\n";
	
	return EXIT_SUCCESS;
}