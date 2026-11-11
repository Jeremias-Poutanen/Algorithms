#include <iostream>
#include <cstdlib>
#include <random>
#include <chrono>
#include "heap.h"

// Helper for timing tests
void HeapSortTest(int count)
{
	int* data = new int[count];
	int* result = new int[count];

	// Random numbers
	std::mt19937 generator(std::random_device{}());
	std::uniform_int_distribution<int> distribution(0, 1000000000);

	for (int i = 0; i < count; i++)
	{
		data[i] = distribution(generator);
	}

	Heap myHeap(count);

	// Start timer here so allocation does not get counted
	auto start = std::chrono::steady_clock::now();

	// Insert data into the heap
	for (int i = 0; i < count; i++)
	{
		myHeap.Insert(data[i]);
	}

	auto middle = std::chrono::steady_clock::now();

	// Remove the items into a separate result array
	for (int i = 0; i < count; i++)
	{
		result[i] = myHeap.DelMin();
	}

	auto end = std::chrono::steady_clock::now();

	std::chrono::duration<double, std::milli> insertTime = middle - start;
	std::chrono::duration<double, std::milli> delMinTime = end - middle;
	std::chrono::duration<double, std::milli> totalTime = end - start;

	std::cout << "Elements: " << count << std::endl;
	std::cout << "Insert: " << insertTime.count() << " ms" << std::endl;
	std::cout << "DelMin: " << delMinTime.count() << " ms" << std::endl;
	std::cout << "Total:  " << totalTime.count() << " ms" << std::endl << std::endl;

	delete[] data;
	delete[] result;
}

int main()
{
	int data[] = { 17, 11, 6, 14, 22, 8, 1, 16, 10, 19, 12, 3, 5, 15, 13 };
	const int count = sizeof(data) / sizeof(data[0]);

	Heap myHeap(count);

	// Insert data into the heap
	for (int i = 0; i < count; i++)
	{
		myHeap.Insert(data[i]);
	}

	std::cout << "Heap array: ";
	myHeap.Print();

	// Remove the items into a separate result array
	int result[count];

	for (int i = 0; i < count; i++)
	{
		result[i] = myHeap.DelMin();
	}

	std::cout << "Sorted result: ";
	for (int i = 0; i < count; i++)
	{
		std::cout << result[i] << " ";
	}
	std::cout << std::endl;

	std::cout << "IsEmpty(): " << myHeap.IsEmpty() << std::endl;

	std::cout << std::endl;
	HeapSortTest(100000);
	HeapSortTest(1000000);
	HeapSortTest(10000000);

	std::cout << std::endl << "Times should increase more than linearly, but less than quadratically.";
	std::cout << std::endl << "Execution time for heapsort is O(n log n)" << std::endl;

	return EXIT_SUCCESS;
}