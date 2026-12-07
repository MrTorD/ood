#pragma once

#include <cstdint>

class Issue
{
public:
	Issue(uint32_t copyId, uint32_t readerId, int startDate, int endDate)
		// TODO: Temp
		: m_id(0)
		, m_copyId(copyId)
		, m_readerId(readerId)
		, m_startDate(startDate)
		, m_endDate(endDate)
	{
		if (startDate >= endDate)
		{
			throw InvalidIssueException("Start date can't be greater than end date");
		}
	}

	uint32_t GetId() const
	{
		return m_id;
	}

	uint32_t GetCopyId() const
	{
		return m_copyId;
	}

	uint32_t GetReaderId() const
	{
		return m_readerId;
	}

	uint32_t GetStartDate() const
	{
		return m_startDate;
	}

	uint32_t GetEndDate() const
	{
		return m_endDate;
	}

private:
	uint32_t m_id;
	uint32_t m_copyId;
	uint32_t m_readerId;
	int m_startDate;
	int m_endDate;
};