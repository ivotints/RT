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

void launch_add_vectors(Vector3*, Vector3*, Vector3*, int);

int main(int argc, char* argv[])
{
	(void)argc;
	(void)argv;

	// DEBUG, INFO, WARNING, ERROR, CRITICAL
	Logger::log(DEBUG, "DEBUG message");
	Logger::log(INFO, "INFO message");
	Logger::log(WARNING, "WARNING message");
	Logger::log(ERROR, "ERROR message");
	Logger::log(CRITICAL, "CRITICAL message");

	#ifdef CUDA_AVAILABLE_AT_COMPILE_TIME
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

	int n = 100000;

	// Host memory
	Vector3 *h_a = new Vector3[n];
	Vector3 *h_b = new Vector3[n];
	Vector3 *h_c = new Vector3[n];

	// Init test values
	for (int i = 0; i < n; i++) {
		h_a[i] = Vector3(1.777f/(i + 1), 2.f, 3.f/(i + 1));
		h_b[i] = Vector3(4.111f/(i + 1), 5.f, 6.666f/(i + 1));
	}

	std::cout << GRN << "[INFO]" << RESET << "call launch_add_vectors" << std::endl;
    // 6. Запуск ядра (выполняется на хосте, запускает код на GPU)
	launch_add_vectors(h_a, h_b, h_c, n);

    // Проверка результата
    std::cout << "Результат c[0] = " << h_c[0] << " = " << h_a[0] + h_b[0]  << std::endl; // Ожидаем 3.0
	std::cout << "Результат c[100] = " << h_c[100] << std::endl; // Ожидаем 3.0
	std::cout << "Результат c[1000] = " << h_c[1000] << std::endl; // Ожидаем 3.0
	std::cout << "Результат c[10000] = " << h_c[10000] << std::endl; // Ожидаем 3.0
	std::cout << "Результат c[50000] = " << h_c[50000] << std::endl; // Ожидаем 3.0
	std::cout << "Результат c[75000] = " << h_c[75000] << std::endl; // Ожидаем 3.0
	std::cout << "Результат c[99999] = " << h_c[99999] << " = " << h_a[99999] + h_b[99999] << std::endl; // Ожидаем 3.0

	return EXIT_SUCCESS;
}