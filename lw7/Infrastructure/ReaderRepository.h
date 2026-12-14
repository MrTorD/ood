#pragma once

#include "IReaderRepository.h"
#include "NotFoundException.h"
#include <format>
#include <unordered_map>

class ReaderRepository : public IReaderRepository
{
public:
	Reader GetReader(uint32_t id) const override
	{
		if (!IsReaderExists(id))
		{
			throw NotFoundException(std::format("Reader with id: {} doesn't exist", id));
		}

		return m_readers.at(id);
	}

	bool IsReaderExists(uint32_t id) const override
	{
		return m_readers.contains(id);
	}

	int CreateReader(const std::string& name) override
	{
		++m_lastInsertedId;
		m_readers.insert_or_assign(m_lastInsertedId, Reader(m_lastInsertedId, name));

		return m_lastInsertedId;
	}

	void SaveReader(Reader&& reader) override
	{
		m_readers.insert_or_assign(reader.GetId(), std::move(reader));
	}

private:
	std::unordered_map<uint32_t, Reader> m_readers;
	uint32_t m_lastInsertedId = 0;
};