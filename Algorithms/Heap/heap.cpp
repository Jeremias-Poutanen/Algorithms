#include <iostream>
#include "heap.h"

void Heap::Insert(int key)
{
	if(Length() >= capacity)
	{
		std::cerr << "ERROR: heap reached maximum size!" << std::endl;
		return;
	}

	// If the heap is empty
	if(Length() < 1)
	{
		heapArray[1] = key;
		heapArray[0]++;

		return;
	}

	// 1. Insert the key into first available slot
	int index = Length() + 1;
	heapArray[index] = key;

	// 2. Increment length of the heap
	heapArray[0]++;

	// 3. While heaporder not guaranteed AND we are not at root yet:
	//	- track the newly inserted element
	//	- swap places with parent
	int parent_index = index / 2;

	while(heapArray[parent_index] > heapArray[index] && index > 1)
	{
		// SWAP:
		int tmp = heapArray[parent_index];
		heapArray[parent_index] = heapArray[index];
		heapArray[index] = tmp;

		// Update indicies:
		index = parent_index;
		parent_index = index / 2;
	}

	return;
}

// Removes and returns the smallest key (the root)
int Heap::DelMin()
{
	if(IsEmpty())
	{
		std::cerr << "ERROR: heap is empty!" << std::endl;
		return -1;
	}

	// 1. The smallest key is always at the root
	int minKey = heapArray[1];

	// 2. Move the last element to the root and decrement length of the heap
	heapArray[1] = heapArray[Length()];
	heapArray[0]--;

	// 3. While heaporder not guaranteed AND we still have children:
	//	- find the smaller of the two children
	//	- if it is smaller than the current element, swap places with it
	int index = 1;
	int child_index = index * 2;	// Left child

	while(child_index <= Length())
	{
		// Pick the right child instead if it exists and is smaller
		if(child_index + 1 <= Length() && heapArray[child_index + 1] < heapArray[child_index])
		{
			child_index++;
		}

		// Heap order is OK, we can stop
		if(heapArray[index] <= heapArray[child_index])
		{
			break;
		}

		// SWAP:
		int tmp = heapArray[child_index];
		heapArray[child_index] = heapArray[index];
		heapArray[index] = tmp;

		// Update indicies:
		index = child_index;
		child_index = index * 2;
	}

	return minKey;
}

void Heap::Print()
{
	for(int i = 1; i <= Length(); i++)
	{
		std::cout << heapArray[i] << " ";
	}

	std::cout << std::endl;
}