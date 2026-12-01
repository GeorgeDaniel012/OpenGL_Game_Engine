#include <sstream>
#include "utils.h"

std::vector<std::string> splitString(std::string str, char delim) {
	std::vector<std::string> strings;
	std::stringstream ss(str);
	std::string token;

	while (std::getline(ss, token, delim)) {
		strings.push_back(token);
	}

	return strings;
}

bool isNumber(std::string str)
{
	return false;
}
