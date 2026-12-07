#pragma once

#include "Copy.h"
#include "NotFoundException.h"
#include "Reader.h"
#include <format>
#include <unordered_map>

class IssueAggregate
{
public:
	void CreateIssue(uint32_t idCopy, uint32_t idReader)
	{
		if (!m_readers.contains(idReader))
		{
			throw NotFoundException(std::format("Reader with id: {} doesn't exist\n", idReader));
		}

		if (!m_copies.contains(idCopy))
		{
			throw NotFoundException(std::format("Copy with id: {} doesn't exist\n", idCopy));
		}

		auto reader = m_readers.at(idReader);
		auto copy = m_copies.at(idCopy);

		if (copy.IsIssued())
		{
			throw InvalidIssueException("Can't handle ");
		}
	}

private:
	std::unordered_map<uint32_t, Reader> m_readers;
	std::unordered_map<uint32_t, Copy> m_copies;
};