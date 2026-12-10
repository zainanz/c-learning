#pragma once

#include <map>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <cmath>

#define FLT_DIG 6

typedef struct s_dateData {
	float		val;
	size_t		date_int;
}	dateData;

enum INVALID_DATA {
	INVALID_DATE,
	INVALID_VALUE,
	INCOMPLETE,
	VALID_DATA
};

enum BUFFER_ERRORS {
	BAD_INPUT,
	BAD_DATE,
	BAD_VALUE,
	LARGE_VAL,
	NEGATIVE_VAL,
	MISSING_DATE,
	MISSING_VALUE
};

void	process_file_data(std::map<std::string, dateData>& dd, std::ifstream& file);

int	load_data(std::map<std::string, dateData>& dd);
