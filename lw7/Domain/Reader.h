#pragma once

#include <cstdint>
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

private:
	uint32_t m_id;
	std::string m_name;
};