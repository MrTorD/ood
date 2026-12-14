#pragma once

#include "Book.h"

class IBookRepository
{
public:
	virtual Book GetBook(uint32_t copyId) const = 0;
	virtual uint32_t CreateBook(const std::string& name, const std::string& author) = 0;
	virtual std::vector<Issue> GetReaderIssues(uint32_t readerId) const = 0;
	virtual void RemoveBook(uint32_t copyId) = 0;
	virtual void SaveBook(Book&& book) = 0;

	virtual ~IBookRepository() = default;
};