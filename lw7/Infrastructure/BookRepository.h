#pragma once

#include "IBookRepository.h"
#include "NotFoundException.h"
#include <format>
#include <unordered_map>

class BookRepository : public IBookRepository
{
public:
	Book GetBook(uint32_t bookId) const override
	{
		if (!m_books.contains(bookId))
		{
			throw NotFoundException(std::format("Book with id: {} doesn't exist", bookId));
		}

		return m_books.at(bookId);
	}

	uint32_t CreateBook(const std::string& name, const std::string& author) override
	{
		++m_lastInsertedId;
		m_books.insert_or_assign(m_lastInsertedId, Book(m_lastInsertedId, name, author));
		return m_lastInsertedId;
	}

	std::vector<Issue> GetReaderIssues(uint32_t readerId) const override
	{
		std::vector<Issue> issues;
		for (auto& [key, book] : m_books)
		{
			auto issue = book.GetActiveIssue();
			if (issue.has_value() && issue->GetReaderId() == readerId)
			{
				issues.push_back(*issue);
			}
		}

		return issues;
	}

	void RemoveBook(uint32_t bookId) override
	{
		if (!m_books.contains(bookId))
		{
			throw NotFoundException(std::format("Book with id: {} doesn't exist", bookId));
		}

		m_books.erase(bookId);
	}

	void SaveBook(Book&& book) override
	{
		m_books.insert_or_assign(book.GetId(), std::move(book));
	}

private:
	std::unordered_map<uint32_t, Book> m_books;
	uint32_t m_lastInsertedId = 0;
};