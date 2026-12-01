#include <iostream>
#include <map>
#include <vector>
#include <ranges>
#include <algorithm>

int main()
{
	std::map<int, int> quantities;

	for (int x; std::cin >> x; )
		quantities[x]++;

	std::vector<std::pair<int, int>> value_quantity_pairs(quantities.begin(), quantities.end());

	std::ranges::sort(value_quantity_pairs, std::greater{}, &std::pair<int, int>::second);

	std::cout << std::ranges::fold_left(
		value_quantity_pairs | std::views::take(3) | std::views::keys,
		1, std::multiplies<int>{}
	);
}