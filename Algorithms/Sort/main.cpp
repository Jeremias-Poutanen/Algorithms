#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>

void ShellSort(int* a, int n)
{
	for(int gap = n / 2; gap > 0; gap /= 2)
	{
		for(int i = gap; i < n; i++)
		{
			int value = a[i];
			int j = i;

			while(j >= gap && value < a[j - gap])
			{
				a[j] = a[j - gap];
				j -= gap;
			}

			a[j] = value;
		}
	}
}

// Merges the two sorted parts into one
void Merge(int* a, int* tmp, int left, int middle, int right)
{
	for(int i = left; i <= middle; i++)
	{
		tmp[i] = a[i];
	}

	for(int j = middle + 1; j <= right; j++)
	{
		tmp[right + middle + 1 - j] = a[j];
	}

	int i = left;
	int j = right;

	for (int k = left; k <= right; k++)
	{
		if (tmp[j] < tmp[i])
		{
			a[k] = tmp[j];
			j--;
		}
		else
		{
			a[k] = tmp[i];
			i++;
		}
	}
}

void MergeSort(int* a, int* tmp, int left, int right)
{
	if(left < right)
	{
		int middle = (left + right) / 2;

		MergeSort(a, tmp, left, middle);
		MergeSort(a, tmp, middle + 1, right);
		Merge(a, tmp, left, middle, right);
	}
}

int main()
{
	// *** Task 9.1 ***
	std::cout << "*** Task 9.1 ***" << std::endl << std::endl;

	int testData[] = { 17, 11, 6, 14, 22, 8, 1, 16, 10, 19, 12, 3, 5, 15, 13 };
	const int testCount = sizeof(testData) / sizeof(testData[0]);

	std::cout << "Original: ";
	for (int i = 0; i < testCount; i++)
	{
		std::cout << testData[i] << " ";
	}

	// Shell Sort
	std::vector<int> shellTest(testData, testData + testCount);
	ShellSort(shellTest.data(), testCount);
	std::cout << std::endl << "Shell sort: ";
	for (int i = 0; i < testCount; i++)
	{
		std::cout << shellTest[i] << " ";
	}

	// Merge Sort
	std::vector<int> mergeTest(testData, testData + testCount);
	std::vector<int> mergeTestTmp(testCount);
	MergeSort(mergeTest.data(), mergeTestTmp.data(), 0, testCount - 1);
	std::cout << std::endl << "Merge sort: ";
	for (int i = 0; i < testCount; i++)
	{
		std::cout << mergeTest[i] << " ";
	}

	// std::sort
	std::vector<int> stdTest(testData, testData + testCount);
	std::sort(stdTest.begin(), stdTest.end());
	std::cout << std::endl << "std::sort:  ";
	for (int i = 0; i < testCount; i++)
	{
		std::cout << stdTest[i] << " ";
	}


	// *** Task 9.2 ***
	std::cout << std::endl << std::endl << std::endl << "*** Task 9.2 ***" << std::endl;

	const int sizes[] = { 100, 10000, 1000000 };
	const char* orderNames[] = { "Ordered", "Reverse", "Random" };

	std::random_device randomDevice;
	std::mt19937 generator(randomDevice());
	std::uniform_int_distribution<int> distribution(0, 1000000000);

	for(int size : sizes)
	{
		std::cout << std::endl << "n = " << size << std::endl;
		std::cout << std::left << std::setw(10) << "Order" << std::setw(12) << "Method"
				  << std::right << std::setw(12) << "Total (ms)" << std::setw(15) << "Per item (ns)" << std::endl;

		for (int order = 0; order < 3; order++)
		{
			// Create the data: ordered, reverse ordered or random
			std::vector<int> source(size);
			for (int i = 0; i < size; i++)
			{
				if (order == 0)
				{
					source[i] = i;
				}
				else if (order == 1)
				{
					source[i] = size - i;
				}
				else
				{
					source[i] = distribution(generator);
				}
			}

			// Shell sort
			std::vector<int> shellData = source;

			auto shellStart = std::chrono::steady_clock::now();
			ShellSort(shellData.data(), size);
			auto shellEnd = std::chrono::steady_clock::now();

			std::chrono::duration<double, std::milli> shellTime = shellEnd - shellStart;
			std::cout << std::left << std::setw(10) << orderNames[order] << std::setw(12) << "Shell sort"
					  << std::right << std::fixed << std::setprecision(5) << std::setw(12) << shellTime.count()
					  << std::setprecision(2) << std::setw(15) << shellTime.count() * 1000000.0 / size << std::endl;

			// Merge sort
			std::vector<int> mergeData = source;

			auto mergeStart = std::chrono::steady_clock::now();
			std::vector<int> mergeTmp(size);
			MergeSort(mergeData.data(), mergeTmp.data(), 0, size - 1);
			auto mergeEnd = std::chrono::steady_clock::now();

			std::chrono::duration<double, std::milli> mergeTime = mergeEnd - mergeStart;
			std::cout << std::left << std::setw(10) << orderNames[order] << std::setw(12) << "Merge sort"
					  << std::right << std::fixed << std::setprecision(5) << std::setw(12) << mergeTime.count()
					  << std::setprecision(2) << std::setw(15) << mergeTime.count() * 1000000.0 / size << std::endl;

			// std::sort
			std::vector<int> stdData = source;

			auto stdStart = std::chrono::steady_clock::now();
			std::sort(stdData.begin(), stdData.end());
			auto stdEnd = std::chrono::steady_clock::now();

			std::chrono::duration<double, std::milli> stdTime = stdEnd - stdStart;
			std::cout << std::left << std::setw(10) << orderNames[order] << std::setw(12) << "std::sort"
					  << std::right << std::fixed << std::setprecision(5) << std::setw(12) << stdTime.count()
					  << std::setprecision(2) << std::setw(15) << stdTime.count() * 1000000.0 / size << std::endl;
		}
	}

	return EXIT_SUCCESS;
}