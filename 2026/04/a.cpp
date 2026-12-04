#include <iostream>
#include <string>

int main()
{
	int total = 0;

	for (std::string barcode; std::getline(std::cin, barcode) && !barcode.empty(); )
	{
		int length = 1;

		for (; length < barcode.size(); length++)
		{
			bool is_valid_length = true;

			for (int i = 0; i < length; i++)
			{
				char required = '?';

				for (int j = i; j < barcode.size(); j += length)
				{
					if (barcode[j] != '?')
					{
						if (required != '?' && barcode[j] != required)
						{
							is_valid_length = false;
							break;
						}

						required = barcode[j];
					}

				}
			}

			if (is_valid_length)
				break;
		}

		total += length;
	}

	std::cout << total << '\n';
}
