#pragma once

#include "Reader.h"
#include <cstdint>

class IReaderRepository
{
public:
	virtual Reader GetReader(uint32_t id) const = 0;
	virtual bool IsReaderExists(uint32_t id) const = 0;
	virtual int CreateReader(const std::string& name) = 0;
	virtual void SaveReader(Reader&& reader) = 0;

	virtual ~IReaderRepository() = default;
};