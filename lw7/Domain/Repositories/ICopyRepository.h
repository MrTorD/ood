#pragma once

#include "Copy.h"

class ICopyRepository
{
public:
	virtual Copy GetCopy(uint32_t copyId) const = 0;
	virtual void SaveCopy(Copy&& copy) = 0;

	virtual ~ICopyRepository() = default;
};