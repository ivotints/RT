#include <cstdlib>
#include <iostream>
#include <chrono>
#include <vector>
#include "rt.hpp"
#include "object.hpp"
#include "vector3.hpp"
#include "vector4.hpp"
#include "matrix4.hpp"
#include "process.hpp"
#include "info.hpp"
#include "cuda_simd.hpp"
#include "graphics.hpp"
#include "app_window.hpp"
#include "key_mouse.hpp"
#include "rt_file.hpp"
#include "rt_parser.hpp"

void launch_add_vectors(std::vector<Vector3>&, std::vector<Vector3>&, std::vector<Vector3>&, int);

bool AppWindow::running = true;

int main(int argc, char* argv[])
{
	RT_File rt_file;
	RT_Parser rt_parser(rt_file);
	switch (argc)
	{
	case 1:
		break;
	case 2:
		if (!rt_parser.open(argv[1]) || !rt_parser.read())
			return EXIT_FAILURE;
		break;
	default:
		Logger::log(ERROR, "Wrong number of arguments");
		return EXIT_FAILURE;
		break;
	}
	
	#ifdef CUDA_AVAILABLE_AT_COMPILE_TIME
		printCUDAInfo();	
	#else
		std::cout << GRN << "[INFO]" << RESET << " 🚧 No CUDA support" << std::endl;
	#endif
	
	printSIMDInfo();

// 	Vertex v1(1.111f, 2.222f, 3.333f);
// 	Vertex v2(2.222f, 1.111f, 3.333f);
// 	Vertex v3(3.333f, 2.222f, 1.111f);
// 	VertexTexture vt1(1.999f, 2.888f, 3.777f);
// 	VertexTexture vt2(vt1);
// 	VertexTexture vt3;
// 	vt3 = vt2;
// 	VectorNormal vn1(1, 2, 3);
// 	VectorNormal vn2, vn3(vn1);
// 	vn2 = vn3;

// 	// Face f1(&v1, &vt1, &vn1, &v2, &vt2, &vn2, &v3, &vt3, &vn3);
// 	// Face f1(&v1, &v2, &v3);
// 	Face f1;

// 	std::cout << "Face: " << f1;
// 	std::cout << "Vertex: " << v1 << ";" << std::endl;
// 	std::cout << "VertexTexture: " << vt2 << ";" << std::endl;
// 	std::cout << "VectorNormal: " << vn2 << ";" << std::endl;

// 	Vector3 vec3_a(1.f, 2.f, 3.f);
// 	Vector3 vec3_b(2.f, 1.f, 3.f);
// 	Vector3 vec3_c = vec3_a.cross(vec3_b);
// 	std::cout << "Vector3 (c): " << vec3_c << std::endl;
// 	std::cout << "Vector3 (*): " << vec3_c * 1.5f << std::endl;
// 	Vector4 vec4(1.f, 2.f, 3.f, 4.f);
// 	std::cout << "Vector4: " << vec4 << std::endl;
// 	std::cout << "Vector4 (*): " << vec4 * 1.175f << std::endl;

// 	Vector4 vec4_a(1.f, 2.f, 3.f, 4.f);
// 	Vector4 vec4_b(1.f, 1.f, 1.f, 1.f);
// 	std::cout << "v4 a: " << vec4_a << std::endl;
// 	std::cout << "v4 b: " << vec4_b << std::endl;
// 	std::cout << "dot: " << vec4_a.dot(vec4_b) << std::endl;

// 	Matrix4 m4(1);
// 	std::cout << "matrix: " << m4 << std::endl;


// 	// int deviceCount = 0;
// 	// cudaGetDeviceCount(&deviceCount);
// 	// std::cout << "CUDA devices found: " << deviceCount << std::endl;

// 	// const int size = 512;
// 	// int *d_data;

// 	// // Выделяем память на GPU
// 	// cudaMalloc(&d_data, size * sizeof(int));

// 	// // Запускаем kernel через функцию-обёртку
// 	// launchKernel(d_data, size);

// 	// // Освобождаем память
// 	// cudaFree(d_data);

// 	// std::cout << "Kernel launched successfully.\n";

// 	int n = 1000000;

// 	// Host memory
// 	std::vector<Vector3> h_a(n);
// 	std::vector<Vector3> h_b(n);
// 	std::vector<Vector3> h_c(n);
// 	// std::cout << GRN << "[INFO]" << RESET << "(1st) address is " << h_c << std::endl;

// 	// Init test values
// 	for (int i = 0; i < n; i++) {
// 		h_a[i] = Vector3(1.777f/(i + 1), 2.f, 3.f/(i + 1));
// 		h_b[i] = Vector3(4.111f/(i + 1), 5.f, 6.666f/(i + 1));
// 	}

// 	// Timer starts now
//     auto start = chrono::high_resolution_clock::now();

// 	for (int i = 0; i < n; i++) {
// 		h_c[i] = h_a[i].add_cpp(h_b[i]);
// 	}
	
// 	// Timer ends now
//     auto stop = chrono::high_resolution_clock::now();
//     // Difference is calculated
//     auto duration
//         = chrono::duration_cast<chrono::microseconds>(stop - start);
// 	std::cout << "CPP Time taken in microseconds : " << duration.count() << std::endl;

// 	start = chrono::high_resolution_clock::now();

// 	for (int i = 0; i < n; i++) {
// 		h_c[i] = h_a[i] + h_b[i];
// 	}

// 	stop = chrono::high_resolution_clock::now();
// 	duration
//         = chrono::duration_cast<chrono::microseconds>(stop - start);
// 	std::cout << "CPU Time taken in microseconds : " << duration.count() << std::endl;

// #ifdef CUDACC
// 	std::cout << GRN << "[INFO]" << RESET << "call launch_add_vectors" << std::endl;
//     // 6. Запуск ядра (выполняется на хосте, запускает код на GPU)
// 	start = chrono::high_resolution_clock::now();
	
// 	// dsl2::initialize();
// 	launch_add_vectors(h_a, h_b, h_c, n);
// 	// dsl2::shutdown();

// 	stop = chrono::high_resolution_clock::now();
// 	duration
//         = chrono::duration_cast<chrono::microseconds>(stop - start);
// 	std::cout << "GPU Time taken in microseconds : " << duration.count() << std::endl;
// #endif
//     // Проверка результата
//     std::cout << "Результат c[0] = " << h_c[0] << " = " << h_a[0] + h_b[0]  << std::endl;
// 	std::cout << "Результат c[100] = " << h_c[100] << std::endl;
// 	std::cout << "Результат c[1000] = " << h_c[1000] << std::endl;
// 	std::cout << "Результат c[10000] = " << h_c[10000] << std::endl;
// 	std::cout << "Результат c[50000] = " << h_c[50000] << std::endl;
// 	std::cout << "Результат c[75000] = " << h_c[75000] << std::endl;
// 	std::cout << "Результат c[99999] = " << h_c[99999] << " = " << h_a[99999] + h_b[99999] << std::endl;

	// Initialize SDL. SDL_Init will return -1 if it fails.
	if ( SDL_Init( SDL_INIT_VIDEO | SDL_INIT_EVENTS ) < 0 ) {
		Logger::log(ERROR, "SDL could not initialize", SDL_GetError());
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "SDL initialize - OK");

	AppWindow appWin;

	if ( !appWin.init()) {
		Logger::log(ERROR, "AppWindow could not initialize");
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "AppWindow initialize - OK");
	

	if ( TTF_Init() == -1) {
		Logger::log(ERROR, "SDL_ttf could not initialize", TTF_GetError());
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "SDL_ttf initialize - OK");

	if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
		Logger::log(ERROR, "SDL_image could not initialize", IMG_GetError());
		return EXIT_FAILURE;
	} else
		Logger::log(INFO, "SDL_image initialize - OK");

	SDL_Surface* p_surface = IMG_Load(BACKGROUND_IMG);
	if (!p_surface) {
		Logger::log(ERROR, "Unable to load backgroud image", IMG_GetError());
	} else{
		Logger::log(DEBUG, "Load backgroud image", BACKGROUND_IMG);
		appWin.p_background = SDL_CreateTextureFromSurface(appWin.p_renderer, p_surface);
		SDL_FreeSurface(p_surface); // surface больше не нужна
		p_surface = nullptr;
		SDL_SetTextureBlendMode(appWin.p_background, SDL_BLENDMODE_NONE);
	}

	appWin.main_menu.init(&appWin);

	// // Fill the window with a white rectangle
	// SDL_FillRect( appWin.p_winSurface, nullptr, SDL_MapRGB( appWin.p_winSurface->format, 200, 200, 200 ) );

	// // Update the window display
	// SDL_UpdateWindowSurface( appWin.p_window );

	// SDL_Renderer* renderer = SDL_CreateRenderer(app_win.window, -1, SDL_RENDERER_ACCELERATED);

	SDL_Event e;
	// int tick = 0;

	RGBA _color;
	_color.RGBA = BACKGROUND_COLOR;
	while (AppWindow::running) {
		while (SDL_PollEvent(&e)) {
			switch (e.type)
			{
			case SDL_QUIT:
					AppWindow::running = false;
				break;
			case SDL_KEYUP:
					key_handler(appWin, e);
				break;
			case SDL_MOUSEBUTTONUP:
					mouse_handler(appWin, e);
				break;
			default:
				break;
			}
		}

		SDL_SetRenderDrawBlendMode(appWin.p_renderer, SDL_BLENDMODE_NONE);
		SDL_SetRenderDrawColor(appWin.p_renderer, _color.ABGR_4[3], _color.ABGR_4[2], _color.ABGR_4[1], _color.ABGR_4[0]);
        SDL_RenderClear(appWin.p_renderer);
		if (appWin.p_background) {
			// int w, h;
			// SDL_GetRendererOutputSize(appWin.p_renderer, &w, &h);
			// SDL_Rect dstRect = { 0, 0, w, h };
			// SDL_RenderCopyEx(appWin.p_renderer, appWin.p_background, nullptr, &dstRect,
			// 					0.0,          // угол в градусах
    		// 					nullptrptr,        // центр вращения (nullptrptr = центр dstRect)
    		// 					SDL_FLIP_HORIZONTAL);
			SDL_RenderCopy(appWin.p_renderer, appWin.p_background, nullptr, nullptr);
			}
		appWin.main_menu.draw();

		SDL_RenderPresent(appWin.p_renderer);

		// // CUDA пишет в GPU память
		// dim3 block(16, 16);
		// dim3 grid((WIDTH + block.x - 1) / block.x, (HEIGHT + block.y - 1) / block.y);
		// fill_kernel<<<grid, block>>>(dev_pixels, WIDTH, HEIGHT, tick++);
		// cudaDeviceSynchronize();

		// // Копия GPU → CPU
		// cudaMemcpy(host_pixels, dev_pixels, WIDTH * HEIGHT * sizeof(uchar4), cudaMemcpyDeviceToHost);

		// // SDL рисует из CPU памяти
		// SDL_UpdateTexture(texture, nullptrptr, host_pixels, WIDTH * sizeof(uchar4));
		// SDL_RenderClear(renderer);
		// SDL_RenderCopy(renderer, texture, nullptrptr, nullptrptr);
		
		
	}

	SDL_DestroyWindow(appWin.p_window);

	// Quit SDL
	TTF_Quit();
	SDL_Quit();

	Logger::log(DEBUG, "EXIT");
	return EXIT_SUCCESS;
}
