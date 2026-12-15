#pragma once

#include <filesystem>
#include <string>

namespace Template
{
	std::string CreateScriptText(std::string_view returnId, std::string_view prefix, std::string_view scriptTemplate);

	inline std::string CreateScriptText(std::string_view returnId, std::string_view scriptTemplate)
	{
		return CreateScriptText(returnId, "", scriptTemplate);
	}

	std::pair<std::filesystem::path, std::string>
		CreateScript(std::string_view prefix, std::string_view scriptTemplate);

	inline std::pair<std::filesystem::path, std::string> CreateScript(std::string_view scriptTemplate)
	{
		return CreateScript("", scriptTemplate);
	}
} //namespace Template
