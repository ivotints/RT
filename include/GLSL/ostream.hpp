#pragma once

#include <ostream>
#include "GLSL/glsl.hpp"

// template <int L>
// std::ostream& operator<<(std::ostream& os, const glsl::vec<L>& v) {
// 	std::string	color[4] = {RED, GRN, BLU, YEL};
// 	os << "(";
// 	for (int i = 0; i < L; ++i) {
// 		os << color[i] << v[i];
// 		if (i < L - 1)
// 			os << RESET << ", ";
// 	}
// 	os << RESET << ")";
// 	return os;
// };

template <typename T, int L>
inline T& operator<<(T& out, const glsl::vec<L>& v) {
	std::string	color[4] = {RED, GRN, BLU, YEL};
	out << "(";
	for (int i = 0; i < L; ++i) {
		out << color[i] << v[i];
		if (i < L - 1)
			out << RESET << ", ";
	}
	out << RESET << ")";
	return out;
};

template <int C, int R>
std::ostream& operator<<(std::ostream& os, const glsl::mat<C, R>& m) {
	std::string	color[4] = {RED, GRN, BLU, YEL};
	os << std::endl;
	// for (int i = 0; i < R; ++i)
	// 	os << m[i] << std::endl;
	// os << std::endl;
	for (int j = 0; j < C; ++j) {
		os << RESET << "│";
		for (int i = 0; i < R; ++i) {
			os << color[j] << m[i][j];
			if (i < R - 1)
				os << "\t";
		}
		os << RESET << "│" << std::endl;
	}
	return os;
};
