#include <iostream>
#include <string>
#include <string_view>

int main()
{
	constexpr std::string_view roygbv{ "roygbv" };
	constexpr int count = static_cast<int>(roygbv.size());

	for (std::string line; std::getline(std::cin, line);)
	{
		int current_ix = 0;
		int total = 0;

		for (const char next : line)
		{
			const int next_ix = static_cast<int>(roygbv.find(next));

			const int jump = (count + next_ix - current_ix - 1) % count + 1;

			total += jump;

			current_ix = next_ix;
		}

		std::cout << total << '\n';
	}
}