#pragma once

class Heap
{
public:
	Heap(int maxSize)
	{
		capacity = maxSize;
		heapArray = new int[capacity + 1];
		heapArray[0] = 0;
	}

	~Heap() { delete[] heapArray; }

	void Insert(int key);
	int DelMin();
	void Print();
	int Length() { return heapArray[0]; } // Length is stored at index 0
	bool IsEmpty() { return Length() == 0; }

private:
	int* heapArray;
	int capacity;

};