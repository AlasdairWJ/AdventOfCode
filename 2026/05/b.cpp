#include <iostream>
#include <string>
#include <set>
#include <bitset>

#include "common.hpp"

int main()
{
	std::string line; 
	std::getline(std::cin, line);

	const auto all_instructions =  parse_instructions(line);

	std::bitset<10'000> flags;

	std::set<int> positions{ 0 };

	while (!positions.empty())
	{
		for (const int position : positions)
			flags.set(position);

		std::set<int> new_positions;

		for (const int position : positions)
		{
			for (const auto instr : all_instructions)
			{
				const int new_position = process(instr, position, true);

				if (!flags.test(new_position))
					new_positions.insert(new_position);
			}
		}

		positions.swap(new_positions);
	}

	int total = 0;

	for (int i = 1; i < flags.size(); i++)
	{
		if (flags.test(i))
			total += i;
	}

	std::cout << total;
}