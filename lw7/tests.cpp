#include "BookRepository.h"
#include "BookService.h"
#include "ReaderRepository.h"
#include "ReaderService.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

class Fixture : public ::testing::Test
{
public:
	Fixture()
		: m_readers(std::make_shared<ReaderRepository>())
		, m_books(std::make_shared<BookRepository>())
		, m_bookService(m_books, m_readers)
		, m_readerService(m_readers)
	{
	}

	void SetUp() override
	{
		auto readerId = m_readerService.CreateReader({ "Reader1, Author1" });
		auto bookId = m_bookService.CreateBook({ "Book1" });
		m_bookService.CreateIssue({ bookId, readerId, 10, 20 });
	}

	void TearDown() override
	{
		m_readers = std::make_shared<ReaderRepository>();
		m_books = std::make_shared<BookRepository>();
	}

	BookService& GetBookService()
	{
		return m_bookService;
	}

	ReaderService& GetReaderService()
	{
		return m_readerService;
	}

private:
	std::shared_ptr<IReaderRepository> m_readers;
	std::shared_ptr<IBookRepository> m_books;
	BookService m_bookService;
	ReaderService m_readerService;
};

TEST_F(Fixture, CreateReader)
{
	auto& readerService = GetReaderService();
	uint32_t id = readerService.CreateReader({ "John" });
	ASSERT_EQ(readerService.GetReader(id).id, id);
	ASSERT_EQ(readerService.GetReader(id).name, "John");
}

TEST_F(Fixture, GetUnexistingReader)
{
	auto& service = GetReaderService();
	ASSERT_THROW(service.GetReader(10), NotFoundException);
}

TEST_F(Fixture, CreateIssue)
{
	auto& bookService = GetBookService();
	auto bookId = bookService.CreateBook({ "Exemplar", "Author" });
	bookService.CreateIssue({ bookId, 1, 30, 40 });
	auto issue = bookService.GetBook(bookId).activeIssue;
	ASSERT_EQ(issue->bookId, bookId);
	ASSERT_EQ(issue->readerId, 1);
	ASSERT_EQ(issue->startDate, 30);
	ASSERT_EQ(issue->endDate, 40);
}

TEST_F(Fixture, CreateIssueWhileAlreadyActive)
{
	auto& service = GetBookService();
	ASSERT_THROW(service.CreateIssue({ 1, 1, 20, 40 }), InvalidIssueException);
}

TEST_F(Fixture, CreateIssueOnUnexistingBook)
{
	auto& service = GetBookService();
	ASSERT_THROW(service.CreateIssue({ 0, 1, 0, 10 }), NotFoundException);
}

TEST_F(Fixture, CreateIssueWithUnexistingReader)
{
	auto& service = GetBookService();
	ASSERT_THROW(service.CreateIssue({ 1, 0, 0, 10 }), NotFoundException);
}

TEST_F(Fixture, CancelIssueAndCreateNewOne)
{
	auto& service = GetBookService();
	service.CancelIssue(1);
	auto Book = service.GetBook(1);
	auto issues = Book.issues;
	ASSERT_EQ(issues.size(), 1);
	ASSERT_EQ(Book.activeIssue.has_value(), false);
	service.CreateIssue({ 1, 1, 0, 10 });
	ASSERT_EQ(service.GetBook(1).activeIssue.has_value(), true);
}

TEST_F(Fixture, CreateIssueWithInvalidInterval)
{
	auto& service = GetBookService();
	ASSERT_THROW(service.CreateIssue({ 1, 1, 10, 0 }), InvalidIssueException);
}

TEST_F(Fixture, RenewIssue)
{
	auto& service = GetBookService();
	auto endDate = service.GetBook(1).activeIssue->endDate;
	service.RenewIssue(1, 20);
	ASSERT_EQ(service.GetBook(1).activeIssue->endDate, endDate + 20);
}

TEST_F(Fixture, RenewIssueSeveralTimes)
{
	auto& service = GetBookService();
	auto endDate = service.GetBook(1).activeIssue->endDate;
	service.RenewIssue(1, 20);
	ASSERT_THROW(service.RenewIssue(1, 10), InvalidIssueException);
}

TEST_F(Fixture, RemoveBook)
{
	auto& service = GetBookService();
	service.RemoveBook(1);
	ASSERT_THROW(service.GetBook(1), NotFoundException);
}

TEST_F(Fixture, RemoveUnexistingBook)
{
	auto& service = GetBookService();
	ASSERT_THROW(service.RemoveBook(10), NotFoundException);
}

TEST_F(Fixture, ReaderIssues)
{
	auto& service = GetBookService();
	auto bookId1 = service.CreateBook({ "Book1", "Author1" });
	auto bookId2 = service.CreateBook({ "Book2", "Author2" });
	auto bookId3 = service.CreateBook({ "Book3", "Author3" });

	service.CancelIssue(1);
	service.CreateIssue({ bookId1, 1, 10, 20 });
	service.CreateIssue({ bookId3, 1, 10, 20 });

	auto issues = service.GetReaderIssues(1);

	ASSERT_EQ(issues.size(), 2);
	ASSERT_EQ(issues[0].bookId, bookId3);
	ASSERT_EQ(issues[1].bookId, bookId1);
}

int main(int argc, char* argv[])
{
	testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}