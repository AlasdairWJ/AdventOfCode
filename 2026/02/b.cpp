#include <iostream>
#include <string>
#include <string_view>

int main()
{
	constexpr std::string_view roygbv{ "roygbv" };
	constexpr int count = static_cast<int>(roygbv.size());

	for (std::string line; std::getline(std::cin, line); )
	{
		int distribution[count]{};

		for (const char next : line)
		{
			const int ix = static_cast<int>(roygbv.find(next));
			distribution[ix]++;
		}

		int total = 6 * distribution[0];
		int current_ix = 0;

		for (int next_ix = count - 1; next_ix > 0; next_ix--)
		{
			if (distribution[next_ix] != 0)
			{
				const int jump = (count + next_ix - current_ix - 1) % count + 1;

				total += jump;

				const int repeat = count * (distribution[next_ix] - 1);

				total += repeat;

				current_ix = next_ix;
			}
		}

		std::cout << total << '\n';	
	}
}