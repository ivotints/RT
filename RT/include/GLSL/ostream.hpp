#pragma once

#include <ostream>
#include "GLSL/glsl.hpp"

template <int L>
std::ostream& operator<<(std::ostream& os, const glsl::vec<L>& v) {
	std::string	color[4] = {RED, GRN, BLU, YEL};
	os << "(";
	for (int i = 0; i < L; ++i) {
		os << color[i] << v[i];
		if (i < L - 1)
			os << RESET << ", ";
	}
	os << RESET << ")";
	return os;
};

template <int C, int R>
std::ostream& operator<<(std::ostream& os, const glsl::mat<C, R>& m) {
	std::string	color[4] = {RED, GRN, BLU, YEL};
	os << std::endl;
	for (int i = 0; i < C; ++i) {
		os << RESET << "│";
		for (int j = 0; j < R; ++j) {
			os << color[i] << m[i][j];
			if (j < R - 1)
				os << "\t";
		}
		os << RESET << "│";
	}
	os << std::endl;
	return os;
};
