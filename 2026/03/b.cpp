#include <iostream>
#include <string>
#include <vector>
#include <set>

int main()
{
	for (std::string line; std::getline(std::cin, line); )
	{
		std::vector<std::string> grid{ line };

		while (std::getline(std::cin, line) && !line.empty())
			grid.emplace_back(line);

		const int size = static_cast<int>(grid.size());

		std::set<std::pair<int, int>> trees;

		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				if (grid[i][j] == '#')
					trees.emplace(i, j);
			}
		}

		int count = 0;

		for (auto it_a = trees.begin(); it_a != trees.end(); ++it_a)
		{
			for (auto it_b = std::next(it_a); it_b != trees.end(); ++it_b)
			{
				const auto [y1, x1] = *it_a;
				const auto [y2, x2] = *it_b;
				const int dx = x2 - x1, dy = y2 - y1;

				if (dx > 0 && dy >= 0) // avoids multi-counting rects
				{
					const int y3 = y1 + dx, x3 = x1 - dy;
					const int y4 = y2 + dx, x4 = x2 - dy;

					const bool in_bounds = 
						(x3 >= 0 && x3 < size) && 
						(y3 >= 0 && y3 < size) && 
						(x4 >= 0 && x4 < size) && 
						(y4 >= 0 && y4 < size);

					if (in_bounds && grid[y3][x3] == '#' && grid[y4][x4] == '#')
						count++;
				}
			}
		}

		std::cout << count << '\n';
	}
}
