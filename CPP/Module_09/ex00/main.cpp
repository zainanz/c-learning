#include "BitcoinExchange.hpp"

int	main(int argc, char *argv[])
{
	std::map<std::string, dateData> dd;

	if (argc != 2) {
		std::cerr << "invalid arguments. ./btc [filename]" << std::endl;
		return 1;
	}
	
	std::ifstream	file(argv[1], std::ifstream::in);
	if (!file.is_open()){
		std::cerr << "could not open file: " << argv[1] << std::endl;
		return 1;
	}
	std::cout << "Reading data.csv.." << std::endl;
	if (load_data(dd)) return 1;
	std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n" << std::endl;	

	std::cout << "Bitcoin exchange value from " << argv[1] << "..." << std::endl;
	process_file_data(dd, file);
	return 0;
}
