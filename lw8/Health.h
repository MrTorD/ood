#pragma once

#include "IComponent.h"

class Health : IComponent<Health>
{
public:
	Health() = default;

	Entity CreateEntity()
	{
		return 4;
	}
};