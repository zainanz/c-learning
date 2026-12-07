#include <iostream>
#include <ctime>

#include <vector>

typedef struct t_winnerData {
	int	value;
	std::vector<t_winnerData *> loosers;
}	winnerData;

typedef struct t_looserData {
	winnerData*	looser;	
	winnerData*	winner;
	size_t		winneridx;
}	looserData;

size_t	binaryHelper(size_t lidx, std::vector<winnerData *>&data, winnerData *wd)
{
	if (lidx == -1) lidx = data.size() - 1;
	size_t fidx, midx;
	fidx = 0;
	midx = ((lidx - fidx) / 2) + fidx;
	while (lidx != fidx)
	{
		if (wd->value > data[midx]->value)
			fidx = midx + 1;
		else
		{
			if (midx == fidx) break ;
			lidx = midx - 1;
		}
		midx = ((lidx - fidx) / 2) + fidx;
	}
	size_t insertidx = midx;
	if (data[midx]->value < wd->value) insertidx++;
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

	lidx = data.size() - 1;
	binaryHelper(lidx, data, wd);
	return ;	
}

void showdata(std::vector<winnerData *>& data)
{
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

void	updateLoosersFromWinners(std::vector<winnerData*>& data, std::vector<looserData>& loosers, winnerData *unpaired)
{
	/*
	winnerData* looser;	
	winnerData*	winner;
	size_t		winneridx;
	*/
	looserData tmp;
	for (size_t i = 0; i < data.size();i++){
		if (!data[i]->loosers.size()) continue ;
		tmp.looser = data[i]->loosers.back();
		tmp.winner = data[i];
		tmp.winneridx = i;
		data[i]->loosers.pop_back();
		loosers.push_back(tmp);
	}
	if (unpaired){
		tmp.looser = unpaired;
		tmp.winner = NULL;
		tmp.winneridx = -1;
		loosers.push_back(tmp);
	}
}

void	updateLooserWinnerIndex(std::vector<looserData>& loosers, size_t insertionidx){
	for (size_t i = 0; i < loosers.size(); i++) if (loosers[i].winner && loosers[i].winneridx >= insertionidx) loosers[i].winneridx++;
}
std::vector<int> v_jseq;
void	addLoosersToData(std::vector<winnerData*>& data, std::vector<looserData>& loosers){
	size_t	idx = 0;
	size_t	prev_idx = -1;
	bool	lastidx = false;
	size_t i = 2;
	size_t insertionidx;
	while(i < v_jseq.size())
	{
		idx = v_jseq[i] - 1;
		if (idx >= loosers.size()){
			idx = loosers.size() - 1;
			lastidx = true;
		}
		for (size_t j = idx; j >= 0 && j != prev_idx; j--) {
			insertionidx = binaryHelper(loosers[j].winneridx, data, loosers[j].looser);	
			updateLooserWinnerIndex(loosers, insertionidx);
		}
		prev_idx = idx;
		if (lastidx) break ;
		i++;
	}
}

void	babyjohnson(std::vector<winnerData *>& dset, std::vector<winnerData *>& data){
	winnerData					*tmp;
	int							val;
	size_t						idx;
	std::vector<winnerData *>	winners;

	if (dset.size() == 1) {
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
	winnerData	*unpaired = NULL;
	if (idx < dset.size()) unpaired = dset[idx];
	babyjohnson(winners, data);
	std::vector<looserData> loosers;
	updateLoosersFromWinners(data, loosers, unpaired);
	addLoosersToData(data, loosers);
	return ;
}
bool	isSorted(std::vector<winnerData *>& data)
{
        for (size_t i = 1; i < data.size(); i++) if (data[i - 1]->value > data[i]->value) return 0;
        return 1;
}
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
#include <sys/time.h>
int main(void)
{
	std::vector<winnerData *> data;
	std::vector<winnerData *> dset;
	timeval start, end;
	bool issorted = true;
	size_t tested = 0;
	long time_us;
	#define MAX_NUMS 3001

	std::srand(time(0));
	time_t t_start = std::time(NULL);
	generateJSeq(MAX_NUMS);
	for (size_t i = 0; i < MAX_NUMS; i++)
	{
		winnerData *tmp = new winnerData();
		tmp->value = std::rand() % 100000;
		dset.push_back(tmp);
	}
	while (std::time(NULL) - t_start < 30 * 60)
	{
		for (size_t i = 0; i < dset.size(); i++) dset[i]->value = std::rand() % 100000;
    	gettimeofday(&start, NULL);
		babyjohnson(dset, data);
    	gettimeofday(&end, NULL);
		time_us = (end.tv_sec - start.tv_sec) * 1000000L + (end.tv_usec - start.tv_usec);
		issorted = isSorted(data);
		std::cout << "isSorted: " << tested << " - time taken: " << time_us << " us" << std::endl;
		if (!issorted) {
			showdata(dset);
			showdata(data);
			std::cerr << "ERROR OCCURED UNSORTED DATA" << std::endl;
			exit(1);
		}
		if (data.size() != dset.size()){
			showdata(dset);
			showdata(data);
			std::cerr << "Error: data's and dset's size is not the same." << std::endl;
			exit(1);
		}
		data.clear();
		tested++;
	}
	for (size_t i = 0; i < dset.size(); i++) delete dset[i];
	data.clear();
	dset.clear();
	std::cout << "ALLL GOOD!" << std::endl;
	return 1;
}
