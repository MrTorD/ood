#pragma once

#include "RenderSystem.h"

class World
{
public:
	World()
		: m_render(m_registry)
	{

	}

	void Update(float dt)
	{
		m_render.Update(dt);
	}

private:
	Registry m_registry;
	RenderSystem m_render;
};