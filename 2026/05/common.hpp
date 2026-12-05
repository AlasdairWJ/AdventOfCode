#ifndef __COMMON_HPP
#define __COMMON_HPP

#include <string_view>
#include <vector>

enum class instruction_type
{
	invalid,
	digit,
	multiply,
	divide,
	replace,
	octal,
	backspace
};

struct instruction
{
	instruction_type type;
	int digit; 
	int second_digit; 
};

int to_digit(const char c)
{
	return static_cast<int>(c - '0');
}

instruction parse_instruction(const std::string_view str)
{
	if (str == std::string_view{ "[oct]" })
		return instruction{ instruction_type::octal };
	
	if (str == std::string_view{ "[bksp]" })
		return instruction{ instruction_type::backspace };

	if (str[1] == '*')
		return instruction{ instruction_type::multiply, to_digit(str[2]) };

	if (str[1] == '/')
		return instruction{ instruction_type::divide, to_digit(str[2]) };

	if (str.length() == 3)
		return instruction{ instruction_type::digit, to_digit(str[1]) };

	return instruction{ instruction_type::replace, to_digit(str[1]), to_digit(str[4]) };
}

auto parse_instructions(const std::string_view line)
{
	std::vector<instruction> instructions;

	for (auto ix = line.find('['); ix != std::string_view::npos; ix = line.find('[', ix))
	{
		const auto ix2 = line.find(']', ix);

		const auto instr_str = line.substr(ix, ix2 - ix + 1);

		instructions.push_back(parse_instruction(instr_str));

		ix = ix2;
	}

	return instructions;
}

int make_octal(int x)
{
	int y = 0;
	
	for (int p = 1; x != 0; p *= 10, x /= 8)
		y += p * (x % 8);

	return y;
}

int replace_digits(int x, const int a, const int b)
{
	if (x == 0 && a == 0)
		return b;

	int y = 0;
	
	for (int p = 1; x != 0; p *= 10, x /= 10)
	{
		int d = x % 10;
		if (d == a)
			d = b;

		y += p * d;
	}

	return y;
}

int process(const instruction instr, const int value, const bool limited)
{
	const auto [type, digit, second_digit] = instr;

	int new_value;

	switch (type)
	{
	case instruction_type::digit:
		new_value = 10 * value + digit;
		break;

	case instruction_type::multiply:
		new_value = value * digit;
		break;

	case instruction_type::divide:
		new_value = value / digit;
		break;

	case instruction_type::replace:
		new_value = replace_digits(value, digit, second_digit);
		break;

	case instruction_type::octal:
		new_value = make_octal(value);
		break;

	case instruction_type::backspace:
		new_value = value / 10;
		break;

	default:
		break;
	}

	return (!limited || new_value < 10'000) ? new_value : value;
}

#endif // __COMMON_HPP