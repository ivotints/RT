#pragma once

#include <iostream>
// #include "object.hpp"
#include "GLSL/glsl.hpp"
#include "ANSI_color_codes.hpp"
#include "app_window.hpp"


inline void terminalLine(const std::string &str) {
    std::cout << "\r" << str << std::flush;
}

inline const std::string typeToString(ObjectType type) {
    switch (type) {
        case CAMERA: return "CAMERA";
        case PLANE: return "PLANE";
        case SPHERE_PLANE: return "SPHERE_PLANE";
        case CYLINDER_PLANE: return "CYLINDER_PLANE";
        case CONE_PLANE: return "CONE_PLANE";
        case SPHERE: return "SPHERE";
        case CYLINDER: return "CYLINDER";
        case CONE: return "CONE";
        case CUBE: return "CUBE";
        case PYRAMID: return "PYRAMID";
        case ICOSPHERE: return "ICOSPHERE";
        case CONE_TRUNC: return "CONE_TRUNC";
        case PYRAMID_TRUNC: return "PYRAMID_TRUNC";
        case TORUS: return "TORUS";
        case SPHERE_ALT: return "SPHERE_ALT";
        // case AMBIANCE: return "AMBIANCE";
        case DIRECT: return "DIRECT";
        case PARALLEL: return "PARALLEL";
        case SQUARE_LIGHT: return "SQUARE_LIGHT";
        case CIRCLE_LIGHT: return "CIRCLE_LIGHT";
        case SPHERE_LIGHT: return "SPHERE_LIGHT";
        case MESH_OBJ: return "MESH_OBJ";
        default: return "UNKNOWN_TYPE";
    }
}

inline void printObjectInfo(const Object* obj) {
	std::string str = CLEAR;
	str += "Object: " + typeToString(obj->type) + " (id = " + std::to_string(obj->id) + ");";
	str += "\tCoordinates: ";
	str += RED + std::to_string(obj->basis.coord.x) + " ";
	str += BLU + std::to_string(obj->basis.coord.y) + " ";
	str += GRN + std::to_string(obj->basis.coord.z);
	str += RESET;
	str += ";\tlen(i) = ";
	str += RED + std::to_string(glsl::length(obj->basis.i));
	str += RESET;
	str += " len(j) = ";
	str += BLU + std::to_string(glsl::length(obj->basis.j));
	str += RESET;
	str += " len(k) = ";
	str += GRN + std::to_string(glsl::length(obj->basis.k));
	str += RESET;
	str += ";";
	terminalLine( str );
}

inline void printActiveObjectsInfo(AppWindow& appWin) {
	printObjectInfo(appWin.getActiveCamera());
	std::cout << std::endl;
	
	Shape* shape = appWin.getActiveShape();
	if ( shape != nullptr ) {
		printObjectInfo(shape);
		std::cout << std::endl;
	}

	Plane* plane = appWin.getActivePlane();
	if ( plane != nullptr ) {
		printObjectInfo(plane);
		std::cout << std::endl;
	}

	Light* light = appWin.getActiveLight();
	if ( light != nullptr ) {
		printObjectInfo(light);
		std::cout << std::endl;
	}
}
