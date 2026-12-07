#pragma once

#include "ICopyRepository.h"
#include "IReaderRepository.h"
#include "IssueDto.h"
#include "NotFoundException.h"
#include <format>
#include <memory>

class BookService
{
public:
	BookService(std::unique_ptr<ICopyRepository> copyRepository, std::unique_ptr<IReaderRepository> readerRepository)
		: m_copyRepository(std::move(copyRepository))
		, m_readerRepository(std::move(readerRepository))
	{
	}

	void CreateReader(uint32_t id, const std::string& name)
	{
		m_readerRepository->SaveReader(Reader(id, name));
	}

	Copy GetCopy(uint32_t copyId) const
	{
		return m_copyRepository->GetCopy(copyId);
	}

	void CreateCopy(uint32_t id)
	{
		m_copyRepository->SaveCopy(Copy(id));
	}

	std::vector<IssueDto> GetIssues(uint32_t copyId) const
	{
		auto copy = m_copyRepository->GetCopy(copyId);
		auto& issues = copy.GetIssues();

		std::vector<IssueDto> issueDtos;
		issueDtos.reserve(issues.size());
		for (auto& issue : issues)
		{
			issueDtos.emplace_back(
				issue.GetId(),
				issue.GetCopyId(),
				issue.GetReaderId(),
				issue.GetStartDate(),
				issue.GetEndDate());
		}

		return issueDtos;
	}

	void CreateIssue(uint32_t copyId, uint32_t readerId, int startDate, int endDate) const
	{
		if (!m_readerRepository->IsReaderExists(readerId))
		{
			throw NotFoundException(std::format("Reader with id: {} doesn't exist", readerId));
		}

		auto copy = m_copyRepository->GetCopy(copyId);
		copy.MakeIssue(readerId, startDate, endDate);

		m_copyRepository->SaveCopy(std::move(copy));
	}

	void CancelIssue(uint32_t copyId) const
	{
		auto copy = m_copyRepository->GetCopy(copyId);
		copy.CloseIssue();
		m_copyRepository->SaveCopy(std::move(copy));
	}

private:
	std::unique_ptr<ICopyRepository> m_copyRepository;
	std::unique_ptr<IReaderRepository> m_readerRepository;
};