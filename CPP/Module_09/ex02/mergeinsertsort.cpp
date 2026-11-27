#include <iostream>
#include <vector>

typedef struct t_winnerData {
	int	value;
	std::vector<int> loosers;
}	winnerData;

/*
l / 2 => midpoint -> 0


	s     l     i
 	|     |    |
	3     9    8 

	if i < midpoint {
	// put there
	}
	s = midpoint + 1
*/

void	sortWinners(size_t index, std::vector<winnerData>& dset, std::vector<int>& data)
{
	if (dset.size() == 1) return ;
	if (index == dset.size()) return ;
	if (index <= 0) {
		sortWinner(index + 1, dset, data);
		return ;
	}
	/*
	size_t mididx = data.size() / 2;
	while (1)
	{
		if (dset[index].value < data[mididx]){
			mididx = mididx / 2;
		}
	}
	*/
}

void	babyjohnson(std::vector<winnerData>& dset, std::vector<int>& data){
	std::vector<winnerData> winners;
	int val;
	winnerData tmp;

	if (dset.size() == 1) {
		data.push_back(dset[0].loosers[0]);
		data.push_back(dset[0].value);
		return ;
	}
	size_t idx = 0;
	for (; idx + 1 < dset.size(); )
	{
		if (dset[idx].value > dset[idx + 1].value){
			tmp.value = dset[idx].value;
			tmp.loosers.push_back(dset[idx + 1].value);
		} else {
			tmp.value = dset[idx + 1].value;
			tmp.loosers.push_back(dset[idx].value);
		}
		winners.push_back(tmp);
		tmp.loosers.clear();
		idx += 2;
	}
	babyjohnson(winners, data);
	if (idx < dset.size()) sortWinners(idx, winners, data);
	// append loosers
	for (size_t i = 0; i < winners.size(); i++)
	{
		std::cout << "[" << winners[i].value << ", ";
		for (size_t j = 0; j < winners[i].loosers.size();j++)
		{
			std::cout << winners[i].loosers[j] << "]";
			if (i + 1 != winners.size() || idx < dset.size()) std::cout << ", ";
		}
	}
	if (idx < dset.size()) std::cout << "[" << dset[idx].value << "]" << std::endl;
	std::cout << std::endl << std::endl;
	return ;
}
int main(void)
{
	std::vector<int> ddset = {4, 2, 7, 13, 3, 6, 5};
	std::vector<int> data;
	std::vector<winnerData> dset;
	for (size_t i = 0; i < ddset.size(); i++)
	{
		winnerData tmp;
		tmp.value = ddset[i];
		dset.push_back(tmp);
	}
	babyjohnson(dset, data);
	for (size_t i = 0; i < data.size(); i++)
	{
		std::cout << data[i] << " ";
	}
}
