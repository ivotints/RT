#include "utils.hpp"
#include <algorithm>

#define UNPRINT_CHARS " \a\b\t\v\f"

void space(std::string& str) {
	std::string upc(UNPRINT_CHARS);

	std::string::iterator it = upc.begin();
	for (; it != upc.end(); ++it)
		std::replace(str.begin(), str.end(), *it, ' ');	
}

void trim(std::string& str) {
	std::size_t position = str.find_first_not_of(UNPRINT_CHARS);
	if (position != std::string::npos)
		str.erase(0, position);
	position = str.find_last_not_of(UNPRINT_CHARS);
	if (position != std::string::npos) {
		if (++position < str.length())
			str.erase(position);
	}
}