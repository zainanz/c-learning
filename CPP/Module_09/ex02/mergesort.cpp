#include <iostream>
#include <vector>
#include <cstdlib>

void	merge(std::vector<int>& tvals, std::vector<int>&tmp, size_t left, size_t mid, size_t right)
{
	size_t right_i = mid + 1;
	size_t left_i = left;
	size_t ki = left;
	for (;left_i <= mid && right_i <= right;)
	{
		if (tvals[left_i] > tvals[right_i])
			tmp[ki++] = tvals[right_i++];
		else
			tmp[ki++] = tvals[left_i++];
	}
	for (; left_i <= mid;) tmp[ki++] = tvals[left_i++];
	for (; right_i<= right;) tmp[ki++] = tvals[right_i++];
	for (size_t i = left; i < ki; i++) tvals[i] = tmp[i];
	return ;
}

void	mergeSort(std::vector<int>& tvals, std::vector<int>& tmp, size_t left, size_t right)
{
	if (left >= right) return ;
	size_t mid = left + (right - left) / 2;
	mergeSort(tvals, tmp, left, mid); 
	mergeSort(tvals, tmp, mid + 1, right);
	merge(tvals, tmp, left, mid, right);
	return ;
}

int	isSorted(const std::vector<int>& check)
{
	for (size_t i = 1; i < check.size(); i++) if (check[i - 1] > check[i]) return 0;
	return 1;
}

int	main(void)
{
	std::srand(time(NULL));
	std::vector<int> original;
	for (int i = 0; i < 90000; i++) original.push_back(std::rand());
	std::vector<int> tmp(original.size());
	

	clock_t start = clock();
	mergeSort(original, tmp, 0, original.size() -1);
	clock_t end = clock();
	double	elapsed = ((static_cast<double>(end) - static_cast<double>(start)) / CLOCKS_PER_SEC) * 1000.0;
	std::cout << "merge time: " << elapsed << std::endl;

	/*
	std::cout << "tmp: " ;
	for (size_t i = 0; i < tmp.size(); i++) std::cout << tmp[i] << " "; 
	std::cout << std::endl;
	*/

	if (isSorted(original))
		std::cout << "Vector is all sorted!" << std::endl;
	else
		std::cout << "Vector is not sorted!" << std::endl;
	return 0;
}
