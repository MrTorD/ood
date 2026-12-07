#pragma once

#include "InvalidIssueException.h"
#include "Issue.h"
#include <vector>

class Copy
{
public:
	Copy(uint32_t id)
		: m_id(id)
	{
	}

	uint32_t GetId() const
	{
		return m_id;
	}

	const std::vector<Issue>& GetIssues() const
	{
		return m_issues;
	}

	std::optional<Issue> GetActiveIssue() const
	{
		return m_activeIssue
			? std::optional(*m_activeIssue)
			: std::nullopt;
	}

	bool IsIssued() const
	{
		return m_activeIssue != nullptr;
	}

	void MakeIssue(uint32_t readerId, int startDate, int endDate)
	{
		if (m_activeIssue != nullptr)
		{
			throw InvalidIssueException("This copy has already active issue, can't make a new one");
		}

		m_issues.emplace_back(m_id, readerId, startDate, endDate);
		m_activeIssue = &m_issues.back();
	}

	void CloseIssue()
	{
		m_activeIssue = nullptr;
	}

private:
	uint32_t m_id;
	std::vector<Issue> m_issues;
	Issue* m_activeIssue = nullptr;
};