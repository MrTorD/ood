#pragma once

#include "InvalidIssueException.h"
#include "Issue.h"
#include "Reader.h"
#include <vector>
#include <optional>

class Book
{
public:
	Book(uint32_t id, const std::string& name, const std::string& authorName)
		: m_id(id)
		, m_name(name)
		, m_authorName(authorName)
	{
	}

	uint32_t GetId() const
	{
		return m_id;
	}

	std::string GetName() const
	{
		return m_name;
	}

	std::string GetAuthorName() const
	{
		return m_authorName;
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

	void MakeIssue(Reader& reader, int startDate, int endDate)
	{
		if (m_activeIssue != nullptr)
		{
			throw InvalidIssueException("This book has already active issue, can't make a new one");
		}

		if (reader.GetIssuedBooksCount() > 5)
		{
			throw InvalidIssueException("Reader can't have more than 5 issued copies");
		}

		reader.AddIssuedBook(m_id);
		m_issues.emplace_back(m_id, reader.GetId(), startDate, endDate);
		m_activeIssue = &m_issues.back();
	}

	void RenewIssue(int renewPeriod)
	{
		if (m_activeIssue == nullptr)
		{
			throw InvalidIssueException("This book hasn't active issue");
		}

		m_activeIssue->Renew(renewPeriod);
	}

	void CloseIssue(Reader& reader)
	{
		m_activeIssue = nullptr;
		reader.RemoveIssuedBook(m_id);
	}

private:
	uint32_t m_id;
	std::string m_name;
	std::string m_authorName;
	std::vector<Issue> m_issues;
	Issue* m_activeIssue = nullptr;
};