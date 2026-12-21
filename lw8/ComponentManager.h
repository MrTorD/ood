#pragma once

#include "IComponentArray.h"
#include <memory>
#include <unordered_map>

class ComponentManager
{
public:
	template <typename T>
	void AddComponent()
	{
	}

private:
	std::unordered_map<const char*, std::shared_ptr<IComponentArray>> m_components;
};