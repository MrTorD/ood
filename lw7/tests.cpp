#include "BookService.h"
#include "CopyRepository.h"
#include "ReaderRepository.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

class IssueFixture : public ::testing::Test
{
public:
	BookService service;

	IssueFixture()
		: service(std::make_unique<CopyRepository>(), std::make_unique<ReaderRepository>())
	{
		service.CreateCopy(0);
		service.CreateReader(0, "John");
		service.CreateIssue(0, 0, 0, 10);
	}

	void AssertIssue(const IssueDto& issue, uint32_t copyId, uint32_t readerId, int startDate, int endDate)
	{
		ASSERT_EQ(issue.copyId, copyId);
		ASSERT_EQ(issue.readerId, readerId);
		ASSERT_EQ(issue.startDate, startDate);
		ASSERT_EQ(issue.endDate, endDate);
	}
};

TEST_F(IssueFixture, CreateIssue)
{
	AssertIssue(service.GetCopy(0).issues[0], 0, 0, 0, 10);
}

TEST_F(IssueFixture, CreateIssueWhileAlreadyActive)
{
	ASSERT_THROW(service.CreateIssue(0, 0, 20, 40), InvalidIssueException);
}

TEST_F(IssueFixture, CreateIssueOnUnexistingCopy)
{
	ASSERT_THROW(service.CreateIssue(1, 0, 0, 10), NotFoundException);
}

TEST_F(IssueFixture, CreateIssueWithUnexistingReader)
{
	ASSERT_THROW(service.CreateIssue(0, 1, 0, 10), NotFoundException);
}

TEST_F(IssueFixture, CancelIssueAndCreateNewOne)
{
	service.CancelIssue(0);
	auto copy = service.GetCopy(0);
	auto issues = copy.issues;

	ASSERT_EQ(issues.size(), 1);
	AssertIssue(issues[0], 0, 0, 0, 10);
	ASSERT_EQ(copy.activeIssue.has_value(), false);

	service.CreateIssue(0, 0, 0, 10);
	ASSERT_EQ(service.GetCopy(0).activeIssue.has_value(), true);
}

TEST_F(IssueFixture, CreateIssueWithInvalidInterval)
{
	ASSERT_THROW(service.CreateIssue(0, 0, 10, 0), InvalidIssueException);
}

int main(int argc, char* argv[])
{
	testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}