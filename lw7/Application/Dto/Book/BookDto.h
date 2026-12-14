#pragma once

#include "IssueDto.h"
#include <optional>
#include <string>
#include <vector>

struct BookDto
{
	uint32_t id;
	std::string name;
	std::string authorName;
	std::vector<IssueDto> issues;
	std::optional<IssueDto> activeIssue;
};
