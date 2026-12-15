#include "KWin/Template.hpp"

#include <filesystem>
#include <format>
#include <fstream>
#include <random>

#include "Core/Program.hpp"

namespace Template
{
	static constexpr std::string_view REPLY_FUNC = R"(
function Reply(...values) {{
	callDBus(
		"bedrock.chimera",
		"/bedrock/chimera/{}",
		"bedrock.chimera.ValueAcceptor",
		"Value",
		...values);
}}
)";

	static std::mt19937 RNG { std::random_device {}() };

	static std::uniform_int_distribution<char> RAND_INT(0, 15);
} //namespace Template

std::string
	Template::CreateScriptText(std::string_view returnId, std::string_view prefix, std::string_view scriptTemplate)
{
	std::string result;
	result.reserve(returnId.size() + prefix.size() + scriptTemplate.size() + REPLY_FUNC.size());

	result += prefix;
	result += '\n';
	result += scriptTemplate;
	result += std::format(Template::REPLY_FUNC, returnId);

	return result;
}

std::pair<std::filesystem::path, std::string>
	Template::CreateScript(std::string_view prefix, std::string_view scriptTemplate)
{
	std::filesystem::path tempDirectory = std::filesystem::temp_directory_path();
	std::string_view	  tempDirectoryView = std::string_view(tempDirectory.native());

	std::string filePathString;
	filePathString.reserve(16 + tempDirectoryView.size());

	filePathString += tempDirectoryView;
	filePathString += "/Script";
	for (int32_t i = 0; i < 8; i++)
		filePathString += Template::RAND_INT(Template::RNG) + 65; // A-P

	std::filesystem::path filePath { std::move(filePathString) };
	std::string_view	  id = std::string_view(filePath.native());
	id = id.substr(id.size() - 8);

	std::ofstream file { filePath };
	// FIXME: Not a particularly graceful time to exit. Probably needs better care.
	if (!file.is_open()) QuitImmediate(6, "Failed to create KWin script file.");
	file << CreateScriptText(id, prefix, scriptTemplate);
	file.close();

	return { filePath, id.data() };
}
