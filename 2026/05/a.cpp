#include <iostream>
#include <string>
#include <initializer_list>
#include <set>
#include <numeric>

#include "common.hpp"

int process(const std::initializer_list<instruction> instructions)
{
	int value = 0;

	for (const auto instr : instructions)
		value = process(instr, value, false);

	return value;
}

int main()
{
	std::string line; 
	std::getline(std::cin, line);

	const auto all_instructions =  parse_instructions(line);

	const int count = all_instructions.size();

	std::set<int> results{ 0 };

	for (int i1 = 0; i1 < count; i1++)
	{
		results.insert( process( { all_instructions[i1] } ) );

		for (int i2 = 0; i2 < count; i2++)
		{
			results.insert( process( { all_instructions[i1], all_instructions[i2] } ) );

			for (int i3 = 0; i3 < count; i3++)
			{
				results.insert( process( { all_instructions[i1], all_instructions[i2] , all_instructions[i3] } ) );
			}
		}
	}

	std::cout << std::accumulate(results.begin(), results.end(), 0);
}