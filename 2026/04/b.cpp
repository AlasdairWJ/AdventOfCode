#include <iostream>
#include <string>

int main()
{
	std::string barcode;

	for (std::string line; std::getline(std::cin, line) && !line.empty(); )
		barcode.append(line);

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

	std::cout << length << '\n';
}
