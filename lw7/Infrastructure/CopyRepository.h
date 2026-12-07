#pragma once

#include "ICopyRepository.h"
#include "NotFoundException.h"
#include <format>
#include <unordered_map>

class CopyRepository : public ICopyRepository
{
public:
	Copy GetCopy(uint32_t copyId) const override
	{
		if (!m_copies.contains(copyId))
		{
			throw NotFoundException(std::format("Copy with id: {} doesn't exist", copyId));
		}

		return m_copies.at(copyId);
	}

	void SaveCopy(Copy&& copy) override
	{
		m_copies.insert_or_assign(copy.GetId(), std::move(copy));
	}

private:
	std::unordered_map<uint32_t, Copy> m_copies;
};