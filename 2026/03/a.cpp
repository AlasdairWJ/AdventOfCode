#include <iostream>
#include <string>
#include <vector>

int main()
{
	for (std::string line; std::getline(std::cin, line); )
	{
		std::vector<std::string> grid{ line };

		while (std::getline(std::cin, line) && !line.empty())
			grid.emplace_back(line);

		const int size = static_cast<int>(grid.size());

		int count = 0;

		for (int i = 0; i < size - 1; i++)
		{
			std::vector<int> trees;

			for (int j = 0; j < size; j++)
				if (grid[i][j] == '#')
					trees.push_back(j);

			if (trees.size() < 2)
				continue;

			for (auto it_a = trees.begin(); it_a != trees.end(); ++it_a)
			{
				for (auto it_b = it_a + 1; it_b != trees.end(); ++it_b)
				{
					const int x1 = *it_a;
					const int x2 = *it_b;
					const int s = x2 - x1;

					if (i + s < size && grid[i + s][x1] == '#' && grid[i + s][x2] == '#')
						count++;
				}
			}
		}

		std::cout << count << '\n';
	}
}
