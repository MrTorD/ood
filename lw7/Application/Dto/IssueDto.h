#pragma once

#include <cstdint>

struct IssueDto
{
	uint32_t id;
	uint32_t m_copyId;
	uint32_t m_readerId;
	int m_startDate;
	int m_endDate;
};