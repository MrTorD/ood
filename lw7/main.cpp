#include "BookService.h"
#include "CopyRepository.h"
#include <iostream>

int main()
{
	BookService service(std::make_unique<CopyRepository>());

	service.CreateCopy(0);
	service.CreateIssue(0, 0);

	for (auto issues = service.GetIssues(0); auto& [id, status] : issues)
	{
		std::cout << std::format("Issue: id:{}, status:{}\n", id, (int)status);
	}
}