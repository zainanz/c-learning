#include <iostream>
#include <ctime>

#include <vector>

typedef struct t_winnerData {
	int	value;
	std::vector<t_winnerData *> loosers;
}	winnerData;

typedef struct t_looserData {
	int		value;	
	winnerData*	winner;
	size_t		winneridx;
}

size_t	binaryHelper(size_t lidx, std::vector<winnerData *>&data, winnerData *wd)
{
	size_t fidx, midx;
	fidx = 0;
	midx = ((lidx - fidx) / 2) + fidx;
//	std::cout << "pre helper" << midx << std::endl;
	while (lidx != fidx)
	{
	//	std::cout << "fidx, midx, lidx: " <<fidx << ", " << midx <<", " << lidx<< std::endl;
		if (wd->value > data[midx]->value)
			fidx = midx + 1;
		else
		{
			if (midx == fidx) break ;
			lidx = midx - 1;
		}
		midx = ((lidx - fidx) / 2) + fidx;
	}
	//std::cout << "inserting index is at " << midx << std::endl;
	size_t insertidx = midx;
	if (data[midx]->value < wd->value)
		insertidx++;
	data.insert(data.begin() + insertidx, wd);
	return insertidx;
}

void	binaryInsert(std::vector<winnerData *>& data, winnerData *wd)
{
	if (data.size() == 0){
		data.push_back(wd);
		return ;
	}
	size_t lidx;

	//std::cout << "inserting upaired: " << wd->value << std::endl;
	lidx = data.size() - 1;
	binaryHelper(lidx, data, wd);
	return ;	
}

void showdata(std::vector<winnerData *>& data)
{
	std::cout << "data size: " << data.size() << " -> " ;
	for (size_t i = 0; i < data.size(); i++)
	{
		std::cout << data[i]->value << " ";
	}
	std::cout << std::endl << std::endl;
}
static void	insertDataLoosers(std::vector<winnerData *>& data)
{
	if (data.size() == 0){
		return ;
	}
	winnerData *tmp;
	size_t lidx = 0;
	for (size_t i = 0; i < data.size(); i++){
		if (!data[i]->loosers.empty()){
			tmp = data[i]->loosers.back();
			data[i]->loosers.pop_back();
			if (i == 0)
				data.insert(data.begin(), tmp);
			else
			{
				lidx = i - 1;
				binaryHelper(lidx, data, tmp);
			}
			i++;
		}
	}
}

void	babyjohnson(std::vector<winnerData *>& dset, std::vector<winnerData *>& data){
	winnerData					*tmp;
	int							val;
	size_t						idx;
	std::vector<winnerData *>	winners;

	if (dset.size() == 1) {
		data.push_back(dset[0]->loosers.back());
		dset[0]->loosers.pop_back();
		data.push_back(dset[0]);
		return ;
	}
	idx = 0;
	for (; idx + 1 < dset.size(); )
	{
		if (dset[idx]->value > dset[idx + 1]->value){
			dset[idx]->loosers.push_back(dset[idx + 1]);
			tmp = dset[idx];
		} else {
			dset[idx + 1]->loosers.push_back(dset[idx]);
			tmp = dset[idx + 1];
		}
		winners.push_back(tmp);
		idx += 2;
	}
	babyjohnson(winners, data);
	/* create a looser data set with a winner index */
	std::vector<looserData> loosers;
	updateLoosersFromWinners(data, loosers, idx);

	/* use v_jseq [1,3,5,11..] indexes to put values into data exclude the index 1 (already done at base case) */
	/* use binaryHelper to insert in the data -> lidx will be looser's winner index */
	/* increment each looser's index if inserted location <= looser index*/

	// -> OLD IMP: if (idx < dset.size()) binaryInsert(data, dset[idx]); -> WORKS WITHOUT JACOBSTAL's SEQUENCE
	// -> OLD IMP: insertDataLoosers(data); -> WORKS WITHOUT JACOBSTAL's SEQUENCE

	showdata(data);
	return ;
}
bool	isSorted(std::vector<winnerData *> data)
{
        for (size_t i = 1; i < data.size(); i++) if (data[i - 1]->value > data[i]->value) return 0;
        return 1;
}
std::vector<int> v_jseq;
void	generateJSeq(size_t totalnums)
{
	size_t n = totalnums / 2;
	v_jseq.push_back(0);
	v_jseq.push_back(1);
	size_t indexval;
	size_t i = 2;
	while (true)
	{
		indexval = v_jseq[i-1] + (2 * v_jseq[i-2]);
		v_jseq.push_back(indexval);
		if (indexval > n) break ;
		i++;
	}
	std::cout << "seq: [";
	for (size_t i = 2; i < v_jseq.size();i++)
	{
		std::cout << v_jseq[i];
		if (i + 1 != v_jseq.size())
			std::cout << ", ";
		else
			std::cout << "]"<< std::endl;
	}
	return ;
}

int main(void)
{
	std::vector<winnerData *> data;
	std::vector<winnerData *> dset;
	std::srand(time(0));

	bool issorted = true;
	size_t tested = 0;
	std::time_t start = std::time(NULL);
	#define MAX_NUMS 5
	generateJSeq(MAX_NUMS);

	for (size_t i = 0; i < MAX_NUMS; i++)
	{
		winnerData *tmp = new winnerData();
		tmp->value = std::rand() % 100000;
		dset.push_back(tmp);
	}
	babyjohnson(dset, data);
	isSorted(data);
	showdata(data);
	/*
	while (std::time(NULL) - start < 30 * 60)
	{
		for (size_t i = 0; i < MAX_NUMS; i++)
		{
			winnerData *tmp = new winnerData();
			tmp->value = std::rand() % 100000;
			dset.push_back(tmp);
		}
		babyjohnson(dset, data);
		issorted = isSorted(data);
		std::cout << "isSorted: " << tested << std::endl;
		if (!issorted) {
			showdata(dset);
			showdata(data);
			std::cerr << "ERROR OCCURED UNSORTED DATA" << std::endl;
			exit(1);
		}
		for (size_t i = 0; i < dset.size(); i++) delete dset[i];
		dset.clear();
		data.clear();
		tested++;
	}

	std::cout << "ALLL GOOD!" << std::endl;
	*/
	return 1;
}
