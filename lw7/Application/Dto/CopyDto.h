#pragma once

#include "IssueDto.h"
#include <optional>
#include <vector>

struct CopyDto
{
	uint32_t id;
	std::vector<IssueDto> issues;
	std::optional<IssueDto> activeIssue;
};
