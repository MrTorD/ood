#pragma once

#include <stdexcept>

class InvalidIssueException : public std::invalid_argument
{
public:
	using std::invalid_argument::invalid_argument;
};