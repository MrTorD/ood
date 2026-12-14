#pragma once

#include <cstdint>

struct IssueDto
{
	uint32_t bookId;
	uint32_t readerId;
	int startDate;
	int endDate;
};