#pragma once

#include "BookDto.h"
#include "CreateBookDto.h"
#include "CreateIssueDto.h"
#include "CreateReaderDto.h"
#include "IBookRepository.h"
#include "IReaderRepository.h"
#include "IssueDto.h"
#include "NotFoundException.h"
#include <format>
#include <memory>

class BookService
{
public:
	BookService(std::shared_ptr<IBookRepository> bookRepository, std::shared_ptr<IReaderRepository> readerRepository)
		: m_bookRepository(bookRepository)
		, m_readerRepository(readerRepository)
	{
	}

	BookDto GetBook(uint32_t bookId) const
	{
		auto book = m_bookRepository->GetBook(bookId);
		auto& issues = book.GetIssues();

		std::vector<IssueDto> issueDtos;
		issueDtos.reserve(issues.size());
		for (auto& issue : issues)
		{
			issueDtos.emplace_back(
				issue.GetBookId(),
				issue.GetReaderId(),
				issue.GetStartDate(),
				issue.GetEndDate());
		}

		auto activeIssue = book.IsIssued() ? std::optional(issueDtos.back()) : std::nullopt;

		return { book.GetId(), book.GetName(), book.GetAuthorName(), std::move(issueDtos), activeIssue };
	}

	uint32_t CreateBook(CreateBookDto dto)
	{
		return m_bookRepository->CreateBook(dto.name, dto.authorName);
	}

	void RemoveBook(uint32_t id)
	{
		m_bookRepository->RemoveBook(id);
	}

	std::vector<IssueDto> GetReaderIssues(uint32_t readerId)
	{
		auto issues = m_bookRepository->GetReaderIssues(readerId);
		std::vector<IssueDto> dtos;
		dtos.reserve(issues.size());
		for (auto& issue : issues)
		{
			dtos.push_back(IssueDto(issue.GetBookId(), issue.GetReaderId(), issue.GetStartDate(), issue.GetEndDate()));
		}

		return dtos;
	}

	void CreateIssue(CreateIssueDto dto) const
	{
		auto [bookId, readerId, startDate, endDate] = dto;
		Reader reader = m_readerRepository->GetReader(readerId);

		auto book = m_bookRepository->GetBook(bookId);
		book.MakeIssue(reader, startDate, endDate);

		m_readerRepository->SaveReader(std::move(reader));
		m_bookRepository->SaveBook(std::move(book));
	}

	void RenewIssue(uint32_t bookId, int renewPeriod) const
	{
		Book book = m_bookRepository->GetBook(bookId);
		book.RenewIssue(renewPeriod);
	}

	void CancelIssue(uint32_t bookId) const
	{
		auto book = m_bookRepository->GetBook(bookId);
		uint32_t readerId = book.GetActiveIssue()->GetReaderId();

		Reader reader = m_readerRepository->GetReader(readerId);

		book.CloseIssue(reader);
		m_bookRepository->SaveBook(std::move(book));
		m_readerRepository->SaveReader(std::move(reader));
	}

private:
	std::shared_ptr<IBookRepository> m_bookRepository;
	std::shared_ptr<IReaderRepository> m_readerRepository;
};