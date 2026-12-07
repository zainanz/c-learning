#include "RPN.hpp"
static bool	isoperator(char c)
{
	return (c == '*' || c == '+' || c == '-' || c == '/');
}

static int	process_data(std::list<double>& data, char op)
{
	if (data.size() < 2)  return 1;
	double second = data.back();
	data.pop_back();
	double first = data.back();
	data.pop_back();
	if (op == '+') data.push_back(first + second);
	if (op == '*') data.push_back(first * second);
	if (op == '-') data.push_back(first - second);
	if (op == '/') data.push_back(first / second);
	return 0;
}

void	RPN::run(std::string rawstr){
	std::list<double>	sdata;

	for (unsigned int i = 0; i < rawstr.size(); i++)
	{
		if (isspace(rawstr[i])) continue ;
		if (i + 1 < rawstr.size() && isdigit(rawstr[i]) && isdigit(rawstr[i+1])){
			std::cerr << "error: valid values < 10;" << std::endl;
			return ;
		}
		if (isdigit(rawstr[i])) sdata.push_back(rawstr[i] - '0');
		else if (isoperator(rawstr[i])){
			if (process_data(sdata, rawstr[i])){
				std::cerr << "Error: invalid input" << std::endl;
				return ;
			}
		}
		else {
			std::cerr << "error: invalid character " << rawstr[i] << std::endl;
			return ;
		}
	}
	if (sdata.size() != 1)
		std::cerr << "error: invalid input" << std::endl;
	else
		std::cout << sdata.back() << std::endl;
	return ;
}

