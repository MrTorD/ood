#include "BookService.h"
#include "CopyRepository.h"
#include "ReaderRepository.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

class IssueFixture : public ::testing::Test
{
public:
	IssueFixture()
		: service(std::make_unique<CopyRepository>(), std::make_unique<ReaderRepository>())
	{
		service.CreateCopy(0);
		service.CreateReader(0, "John");
		service.CreateIssue(0, 0, 0, 10);
	}

	BookService service;
};

TEST_F(IssueFixture, CreateIssue)
{
	auto issues = service.GetIssues(0);

	ASSERT_EQ(issues.size(), 1);
	ASSERT_EQ(issues[0].id, 0);
}

TEST_F(IssueFixture, CreateIssueWhileAlreadyActive)
{
	auto issues = service.GetIssues(0);

	ASSERT_EQ(issues.size(), 1);
	ASSERT_EQ(issues[0].id, 0);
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

	ASSERT_EQ(service.GetCopy(0).IsIssued(), false);

	service.CreateIssue(0, 0, 0, 10);
	ASSERT_EQ(service.GetCopy(0).IsIssued(), true);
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