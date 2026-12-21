#pragma once

#include "Entity.h"

template <typename T>
class IComponent
{
public:
	Entity CreateEntity()
	{
		static_cast<T*>(this)->CreateEntity();
	}

protected:
	IComponent() = default;
};