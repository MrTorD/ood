#pragma once

#include <cstdint>

class Issue
{
public:
	Issue(uint32_t bookId, uint32_t readerId, unsigned startDate, unsigned endDate)
		: m_bookId(bookId)
		, m_readerId(readerId)
		, m_startDate(startDate)
		, m_endDate(endDate)
		, m_wasRenewed(false)
	{
		if (startDate >= endDate)
		{
			throw InvalidIssueException("Start date can't be greater than end date");
		}
	}

	uint32_t GetBookId() const
	{
		return m_bookId;
	}

	uint32_t GetReaderId() const
	{
		return m_readerId;
	}

	unsigned GetStartDate() const
	{
		return m_startDate;
	}

	unsigned GetEndDate() const
	{
		return m_endDate;
	}

	void Renew(int renewPeriod)
	{
		if (m_wasRenewed)
		{
			throw InvalidIssueException("This issue was already renewed");
		}

		m_endDate += renewPeriod;
		m_wasRenewed = true;
	}

private:
	uint32_t m_bookId;
	uint32_t m_readerId;
	unsigned m_startDate;
	unsigned m_endDate;
	bool m_wasRenewed;
};