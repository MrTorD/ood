#pragma once

#include "CreateReaderDto.h"
#include "IReaderRepository.h"
#include "ReaderDto.h"
#include <memory>

class ReaderService
{
public:
	ReaderService(std::shared_ptr<IReaderRepository> repository)
		: m_repository(repository)
	{
	}

	uint32_t CreateReader(CreateReaderDto dto)
	{
		return m_repository->CreateReader(dto.name);
	}

	ReaderDto GetReader(uint32_t id)
	{
		Reader reader = m_repository->GetReader(id);
		return { reader.GetId(), reader.GetName() };
	}

private:
	std::shared_ptr<IReaderRepository> m_repository;
};