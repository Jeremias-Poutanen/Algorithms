#pragma once
#include <iostream>
#include "heap.h"

void Heap::Insert(int key)
{
	if(Length() >= MAX_SIZE)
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

void Heap::Print()
{
	for(int i = 1; i <= Length(); i++)
	{
		std::cout << heapArray[i] << " ";
	}

	std::cout << std::endl;
}