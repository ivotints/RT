#include "rt_parser.hpp"

using Args = std::vector<std::string>;
using ParseFunction = std::function<bool(const Args &, World &)>;
std::unordered_map<std::string, ParseFunction> createParserMapRT()
{

	std::unordered_map<std::string, ParseFunction> RTparseFunctions;

	// old rt file
	RTparseFunctions["C"] = &createCamera;
	RTparseFunctions["A"] = &createAmbianceLight;
	RTparseFunctions["L"] = &createDirectLight;

	RTparseFunctions["pl"] = &createPlane;
	RTparseFunctions["sp"] = &createSphereShape;
	// RTparseFunctions["cy"] = &createCylinderShape;
	RTparseFunctions["obj"] = &createObjMesh;

	// parallel light – will parse the “PL” identifier
	RTparseFunctions["PL"] = &createParallelLight;

	// // new rt file
	// RTparseFunctions["_co_"] = &createConeShape;
	// RTparseFunctions["_cu_"] = &createCubeShape;
	// RTparseFunctions["_py_"] = &createPyramidShape;
	// RTparseFunctions["_hs_"] = &createHalfSphereShape;

	return RTparseFunctions;
}

// Read file, return vector of vector of strings. Comments removed, blanks removed.
std::vector<std::vector<std::string>> readFile(const char *path)
{
	std::ifstream file(path);

	if (!file)
	{
		Logger::log(LogLevel::ERROR, "cannot open RT file", path);
		return {}; // signal failure by empty result
	}

	std::vector<std::vector<std::string>> result;
	std::string line;

	// read line by line
	while (std::getline(file, line))
	{
		// remove comment
		if (auto pos = line.find('#'); pos != std::string::npos)
			line.erase(pos);

		// split by space, skip empty tokens
		std::vector<std::string> tokens;
		std::istringstream iss(line);
		std::string token;
		while (iss >> token) // '>>' skips whitespace automatically
			tokens.push_back(token);

		if (!tokens.empty()) // skip blank lines
			result.push_back(tokens);
	}

	if (result.empty())
	{
		Logger::log(LogLevel::ERROR, "File contains no data", path);
		return {};
	}

	return result;
}

// Read and store data from scene file
bool parseRT(const char *path, World &world)
{
	auto lines = readFile(path);
	if (lines.empty())
		return false;

	// lookup table for parsing functions
	auto functions_map = createParserMapRT();

	for (auto &line : lines)
	{
		auto it = functions_map.find(line[0]);
		if (it == functions_map.end())
		{
			Logger::log(LogLevel::WARNING, "Unknown identifier in RT file (skipping)", line[0]);
			continue;
		}
		Logger::log(DEBUG, "Oject type is", line[0].c_str());
		bool ok = it->second(line, world);
		if (!ok)
		{
			Logger::log(LogLevel::ERROR, "Failed to parse line: ", line[0]);
			return false;
		}
	}

	return true;
}