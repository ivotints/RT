#include "rt_parser.hpp"

#include <cctype>
#include <fstream>
#include <sstream>
#include <unordered_map>

using ParseFunction = std::function<bool(const Args &, World &)>;

namespace {

struct TokenizedLine
{
	size_t lineNumber;
	Args tokens;
};

std::string toLowerCopy(std::string value)
{
	for (char& c : value)
		c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
	return value;
}

std::vector<TokenizedLine> readTokenizedLines(const char *path)
{
	std::ifstream file(path);

	if (!file)
	{
		Logger::log(LogLevel::ERROR, "cannot open RT file", path);
		return {};
	}

	std::vector<TokenizedLine> result;
	std::string line;
	size_t lineNumber = 0;

	while (std::getline(file, line))
	{
		++lineNumber;

		if (const auto pos = line.find('#'); pos != std::string::npos)
			line.erase(pos);

		Args tokens;
		std::istringstream iss(line);
		std::string token;
		while (iss >> token)
			tokens.push_back(token);

		if (!tokens.empty())
			result.push_back({lineNumber, tokens});
	}

	if (result.empty())
		Logger::log(LogLevel::ERROR, "File contains no data", path);

	return result;
}

struct ParserMaps
{
	std::unordered_map<std::string, ParseFunction> exact;
	std::unordered_map<std::string, ParseFunction> lowercase;
};

ParserMaps createParserMapRT()
{
	ParserMaps maps;
	maps.exact["RT"] = &setRT;

	// exact legacy ids
	maps.exact["C"] = &createCamera;
	// maps.exact["A"] = &createAmbianceLight;
	maps.exact["L"] = &createDirectLight;
	maps.exact["S"] = &createParallelLight;
	// maps.exact["PL"] = &createParallelLight;
	maps.exact["obj"] = &createObjMesh;

	// case-insensitive names
	maps.lowercase["camera"] = &createCamera;
	// maps.lowercase["ambient"] = &createAmbianceLight;
	maps.lowercase["light"] = &createDirectLight;
	maps.lowercase["c"] = &createCamera;
	// maps.lowercase["a"] = &createAmbianceLight;
	maps.lowercase["l"] = &createDirectLight;

	// universal object declaration
	maps.lowercase["plane"] = &createPlane;
	maps.lowercase["pl"] = &createPlane;
	maps.lowercase["sphere_plane"] = &createSpherePlane;
	maps.lowercase["sppl"] = &createSpherePlane;
	maps.lowercase["cylinder_plane"] = &createCylinderPlane;
	maps.lowercase["cypl"] = &createCylinderPlane;
	maps.lowercase["cone_plane"] = &createConePlane;
	maps.lowercase["copl"] = &createConePlane;

	maps.lowercase["sphere"] = &createObject;
	maps.lowercase["sp"] = &createObject;
	maps.lowercase["cylinder"] = &createObject;
	maps.lowercase["cy"] = &createObject;
	maps.lowercase["cone"] = &createObject;
	maps.lowercase["co"] = &createObject;
	maps.lowercase["cube"] = &createObject;
	maps.lowercase["cu"] = &createObject;
	maps.lowercase["pyramid"] = &createObject;
	maps.lowercase["py"] = &createObject;
	maps.lowercase["icosphere"] = &createObject;
	maps.lowercase["is"] = &createObject;
	maps.lowercase["cone_trunc"] = &createObject;
	maps.lowercase["ct"] = &createObject;
	maps.lowercase["pyramid_trunc"] = &createObject;
	maps.lowercase["pt"] = &createObject;
	maps.lowercase["torus"] = &createObject;
	maps.lowercase["to"] = &createObject;
	maps.lowercase["sphere_alt"] = &createObject;
	maps.lowercase["sa"] = &createObject;
	maps.lowercase["sl"] = &createObject;
	maps.lowercase["cl"] = &createObject;
	return maps;
}

} // namespace

bool parseRT(const char *path, World &world)
{
	// ensureMaterialPlaceholders(world);

	auto lines = readTokenizedLines(path);
	if (lines.empty())
		return false;

	auto parserMaps = createParserMapRT();
	size_t warnings = 0;

	for (const auto& line : lines)
	{
		const std::string& key = line.tokens[0];
		ParseFunction fn = nullptr;

		if (auto itExact = parserMaps.exact.find(key); itExact != parserMaps.exact.end())
			fn = itExact->second;
		else
		{
			const std::string lowered = toLowerCopy(key);
			if (auto itLower = parserMaps.lowercase.find(lowered); itLower != parserMaps.lowercase.end())
				fn = itLower->second;
		}

		if (!fn)
		{
			Logger::log(
				LogLevel::WARNING,
				"Line " + std::to_string(line.lineNumber) + ": Unknown identifier (skipping)",
				key
			);
			++warnings;
			continue;
		}

		const bool ok = fn(line.tokens, world);
		if (!ok)
		{
			Logger::log(
				LogLevel::WARNING,
				"Line " + std::to_string(line.lineNumber) + ": Invalid data (skipping)",
				key
			);
			++warnings;
		}
	}

	Logger::log(
		LogLevel::INFO,
		"Parsed scene summary",
		"objects", world.shapes.size() + world.planes.size(),
		"cameras", world.cameras.size(),
		"lights", world.lights.size(),
		"warnings", warnings
	);

	return true;
}