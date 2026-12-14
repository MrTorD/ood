#pragma once

#include "InvalidReaderOperation.h"
#include <cstdint>
#include <set>
#include <string>

class Reader
{
public:
	Reader(uint32_t id, const std::string& name)
		: m_id(id)
		, m_name(name)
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

	int GetIssuedBooksCount() const
	{
		return m_issuedBooks.size();
	}

	void AddIssuedBook(uint32_t copyId)
	{
		if (m_issuedBooks.contains(copyId))
		{
			throw InvalidReaderOperation("This copy is already in reader's issued copies");
		}

		m_issuedBooks.insert(copyId);
	}

	void RemoveIssuedBook(uint32_t copyId)
	{
		if (!m_issuedBooks.contains(copyId))
		{
			throw InvalidReaderOperation("This copy isn't issued for this reader");
		}

		m_issuedBooks.erase(copyId);
	}

private:
	uint32_t m_id;
	std::string m_name;
	std::set<uint32_t> m_issuedBooks;
};