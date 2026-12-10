#include "BitcoinExchange.hpp"

static void	print_buffer_error(BUFFER_ERRORS berror, const std::string& output, size_t line)
{
	switch (berror)
	{
		case BAD_INPUT: {
			std::cerr << "Error: bad input => " << output << " : line " << line << std::endl;
			break ;
		}
		case LARGE_VAL: {
			std::cerr << "Error: too large a number." << " : line " << line << std::endl;
			break ;
		}
		case NEGATIVE_VAL: {
			std::cerr << "Error: not a positive number." << " : line " << line << std::endl;
			break ;
		}
		case BAD_DATE:{
			std::cerr << "Error: invalid date => " << output << " : line " << line << std::endl;
			break ;
		}
		case BAD_VALUE:{
			std::cerr << "Error: invalid value => " << output << " : line " << line << std::endl;
			break ;
		}
		case MISSING_DATE:{
			std::cerr << "Error: empty date => " << output << " : line " << line <<  std::endl;
			break ;
		}
		case MISSING_VALUE:{
			std::cerr << "Error: empty value => " << output << " : line " << line << std::endl;
			break ;
		}
	}
}

static bool	isLeapYear(int year)
{
	return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

static bool is_valid_date(int day, int month, int year)
{
	if (year < 1 || year > 9999 || month < 1 || month > 12) return false;
	int daysInMonth[] = {
		31, 28, 31, 30, 31, 30,
		31, 31, 30, 31, 30, 31
	};
	if (isLeapYear(year)) daysInMonth[1] = 29;
	return (day >= 1 && day <= daysInMonth[month - 1]);
}

static size_t	date_string_to_int(std::string date)
{
	int year = 0;
	int month = 0;
	int day = 0;
	int dashes = 0;
	for (size_t i = 0; i < date.size();i++)
	{
		if (date[i] == '-')
		{
			dashes++;
			if (dashes > 2) throw 0;
			continue ;
		}
		if (!isdigit(date[i])) throw 0;
		if (dashes == 0)  year = (10 * year) + (date[i] - '0');
		else if (dashes == 1) month = (10 * month) + (date[i] - '0');
		else if (dashes == 2) day = (10 * day) + (date[i] - '0');
	}
	if (!is_valid_date(day, month, year)) throw 0;
	return year * 10000 + month * 100 + day;
}

static void	remove_space(std::string& s)
{
	std::string newstr;
	int sidx = 0;
	int eidx = s.size() - 1;
	if (s.size() == 1 && s == " ")
	{
		s = "";
		return ;
	}
	for (unsigned int i = 0; i < s.size();i++)
	{
		if (!isspace(s[i])){
			sidx = i;
			break ;
		}
	}
	for (int i = static_cast<int>(s.size()) - 1; i >= 0; i--)
	{
		if (!isspace(s[i])){
			eidx = i;
			break ;
		}
	}
	s = s.substr(sidx, (eidx + 1) - sidx); 
}

static size_t	extract_key_value(std::string output, std::string& key, std::string& value, std::string bp)
{
	size_t idx = output.find(bp);
	if (idx == std::string::npos) return idx;
	key = output.substr(0, idx);
	value = output.substr(idx + 1, output.size());
	remove_space(key);
	remove_space(value);
	if (key.empty()) throw MISSING_DATE;
	if (value.empty()) throw MISSING_VALUE;
	return idx;
}

int	load_data(std::map<std::string, dateData>& dd)
{
	std::string output;
	std::string	key;
	std::string value;
	size_t		line = 1;
	size_t		tval;
	double		dval;
	char		*endptr;

	std::ifstream file("data.csv", std::ifstream::in); 
	if (!file.is_open()){
		std::cerr << "failed to open: data.csv" << std::endl;
		return 1;
	}
	getline(file, output);
	while (getline(file, output)){
		line++;
		try {
			if (extract_key_value(output, key, value, ",") == std::string::npos) {
			print_buffer_error(BAD_INPUT, output, line);
			continue ;
			}
		}catch (BUFFER_ERRORS be)
		{	
			print_buffer_error(be, output, line);
			continue ;
		}
		try {
			tval = date_string_to_int(key);
		}catch(...){
			print_buffer_error(BAD_DATE, output, line);
			continue ;
		}
		dval = strtod(value.c_str(), &endptr);
		if (endptr && *endptr != 0) {
			print_buffer_error(BAD_VALUE, output, line);
			continue ;
		}
		if (dval < 0){
			print_buffer_error(NEGATIVE_VAL, output, line);
			continue ;
		}
		dd[key].val = strtod(value.c_str(), NULL);
		dd[key].date_int = tval;
	}
	file.close();
	return 0;
}

static std::map<std::string, dateData>::iterator get_closest_lowest(size_t curr_dateint, std::map<std::string, dateData>& dd){
	std::map<std::string, dateData>::iterator it;
	std::map<std::string, dateData>::iterator min_it = dd.begin();

	size_t it_time;
	for (it = dd.begin(); it != dd.end(); it++)
	{
		it_time = it->second.date_int;
		if (it_time < curr_dateint && it_time > min_it->second.date_int) {
			min_it = it; 
		}
	}
	return min_it;
}

void	process_file_data(std::map<std::string, dateData>& dd, std::ifstream& file)
{
	std::string		date;
	std::string 	value;
	float			dval;
	size_t			curr_dateint;
	size_t			line = 1;
	char			*endptr;
	std::string		buffer;

	getline(file, buffer);
	while (getline(file, buffer))
	{
		line++;
		try {
			if (extract_key_value(buffer, date, value, "|") == std::string::npos){
				print_buffer_error(BAD_INPUT, buffer, line);
				continue ;
			}
		} catch (BUFFER_ERRORS be){
			print_buffer_error(be, buffer, line);
			continue ;
		}
		try {
			curr_dateint = date_string_to_int(date);
		}catch(...) {
			print_buffer_error(BAD_DATE, buffer, line);
			continue ;
		}
		dval = strtod(value.c_str(), &endptr);
		if (endptr && *endptr != 0) {
			print_buffer_error(BAD_VALUE, buffer, line);
			continue ;
		}
		if (dval > 1000.0) {
			print_buffer_error(LARGE_VAL, buffer, line);
			continue ;
		}
		if (dval < 0.0) {
			print_buffer_error(NEGATIVE_VAL, buffer, line);
			continue ;
		}
	
		std::map<std::string, dateData>::iterator it = dd.find(date);
		if (it == dd.end()) it = get_closest_lowest(curr_dateint, dd);
		dval *= it->second.val;
	
		std::cout << date << " => " << value <<  " = ";
	
		if (std::fmod(dval, 1.0)  == 0.0 )
			std::cout  << std::fixed <<  std::setprecision(0) << dval << std::endl;
    	else
        	std::cout << std::fixed << std::setprecision(2) << dval << std::endl;
	}
	return ;
}
