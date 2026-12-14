#pragma once

#include <cstdint>

struct CreateIssueDto
{
	uint32_t bookId;
	uint32_t readerId;
	int startDate;
	int endDate;
};
