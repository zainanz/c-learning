#include <iostream>
#include <cstdlib>
#include <sys/time.h>
#include <iomanip>

#include <deque>
#include <vector>

typedef struct t_vc_winnerData {
	int							value;
	std::vector<t_vc_winnerData *> loosers;
} vc_winnerData;

typedef struct t_dq_winnerData {
	int							value;
	std::deque<t_dq_winnerData *> loosers;
} dq_winnerData;

template <typename T>
struct looserData {
	T*	looser;	
	T*	winner;
	size_t		winneridx;
};

template<typename Container, typename Winner>
size_t	binaryHelper(size_t lidx, Container& data, Winner *wd)
{
	if (lidx == (size_t)-1) lidx = data.size() - 1;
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
template <typename Container>
void showdata(Container& data)
{
	for (size_t i = 0; i < data.size(); i++)
	{
		std::cout << data[i]->value << " ";
	}
	std::cout << std::endl;
}

template <typename Container, typename LooserContainer, typename Winner>
void	updateLoosersFromWinners(Container& data, LooserContainer& loosers, Winner *unpaired)
{
	looserData<Winner> tmp;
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

template <typename LooserContainer>
void	updateLooserWinnerIndex(LooserContainer& loosers, size_t insertionidx){
	for (size_t i = 0; i < loosers.size(); i++) if (loosers[i].winner && loosers[i].winneridx >= insertionidx) loosers[i].winneridx++;
}
std::vector<int> v_jseq;
template <typename Container, typename LooserContainer, typename Winner>
void	addLoosersToData(Container& data, LooserContainer& loosers){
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
		for (size_t j = idx; j != prev_idx; j--) {
			insertionidx = binaryHelper<Container, Winner>(loosers[j].winneridx, data, loosers[j].looser);	
			updateLooserWinnerIndex<LooserContainer>(loosers, insertionidx);
		}
		prev_idx = idx;
		if (lastidx) break ;
		i++;
	}
}

template<typename Container, typename LooserContainer, typename Winner>
void	babyjohnson(Container& dset, Container& data){
	Winner		*tmp;
	size_t		idx;
	Container	winners;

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
	Winner	*unpaired = NULL;
	if (idx < dset.size()) unpaired = dset[idx];
	babyjohnson<Container, LooserContainer, Winner>(winners, data);
	LooserContainer loosers;
	updateLoosersFromWinners<Container, LooserContainer, Winner>(data, loosers, unpaired);
	addLoosersToData<Container, LooserContainer, Winner>(data, loosers);
	return ;
}

template <typename Container>
bool	isSorted(Container& data)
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
	return ;
}
template <typename Container, typename Winner>
int fill_container(Container& data_set, int argc, char *argv[])
{
	int		val;
	char	*endptr;
	for (int i = 1; i < argc; i++)
	{
		if (argv[i][0] == 0){
			 return 1;
		}
		val = std::strtol(argv[i], &endptr, 10);
		if (endptr && *endptr != ' ' && *endptr != 0) {
			return 1; 
		}
		Winner *tmp = new Winner();
		tmp->value = val;
		data_set.push_back(tmp);
	}
	return 0;
}
template <typename Container, typename LooserContainer, typename Winner>
int	runTest(int argc, char*argv[], std::string name, int showvalues)
{
	timeval start, end;
	double	time_us;
	bool issorted = true;
	Container data, dset;
	if (fill_container<Container, Winner>(dset, argc, argv)) {
		dset.clear();
		std::cerr << "Invalid value passed" << std::endl;
		return 1;
	}
    gettimeofday(&start, NULL);
	babyjohnson<Container, LooserContainer, Winner>(dset, data);
    gettimeofday(&end, NULL);
	time_us = (end.tv_sec - start.tv_sec) * 1000000.0 + (end.tv_usec - start.tv_usec);
	issorted = isSorted(data);
	if (showvalues)
	{
		std::cout << "Before : ";
		showdata(dset);
		std::cout << "After: ";
		showdata(data);
	}
	int ret = 0;
	if (!issorted) {
		std::cerr << "ERROR OCCURED UNSORTED DATA" << std::endl;
		ret = 1;
	}
	if (data.size() != dset.size()){
		std::cerr << "Error: data's and dset's size is not the same." << std::endl;
		ret = 1;
	}
	std::cout << "Time to process a range of " << data.size() << " elements with std::" << name << " : " << time_us << " us" << std::endl;
	for (size_t i = 0; i < dset.size(); i++) delete dset[i];
	data.clear();
	return ret;
}
int main(int argc, char* argv[])
{
	if (argc == 1) return 0;
	generateJSeq(argc);
	if (runTest<std::vector<vc_winnerData*>, std::vector<looserData<vc_winnerData> >, vc_winnerData>(argc, argv, "vector", true)) return 1;
	if (runTest<std::deque<dq_winnerData*>, std::deque<looserData<dq_winnerData> >, dq_winnerData>(argc, argv, "deque", false)) return 1;
	return 1;
}
