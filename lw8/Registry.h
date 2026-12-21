#pragma once

#include "Entity.h"
#include "RenderTag.h"
#include "Signature.h"
#include <array>
#include <functional>

class Registry
{
public:
	Registry()
		: m_position(100, 200)
	{
		m_entities[0] = {0, 0b1111};
	}

	Entity CreateEntity()
	{
		return { 4, 0b111 };
	}

	template <typename... TArgs>
	void ForEach(Signature signature, const std::function<void((TArgs...))>& action)
	{
		for (auto& entity : m_entities)
		{
			if ((entity.signature & signature) == signature)
			{
				action(m_tag, m_position);
			}
		}
	}

private:
	std::array<Entity, 100> m_entities;
	RenderTag m_tag;
	Position m_position;
};