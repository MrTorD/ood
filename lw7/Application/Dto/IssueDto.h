#pragma once

#include <cstdint>

struct IssueDto
{
	uint32_t copyId;
	uint32_t readerId;
	int startDate;
	int endDate;
};