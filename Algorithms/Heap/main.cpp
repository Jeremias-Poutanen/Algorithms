#include <iostream>
#include "heap.h"

int main()
{
	Heap myHeap;

	myHeap.Insert(4);
	myHeap.Insert(2);
	myHeap.Insert(5);
	myHeap.Insert(3);
	myHeap.Insert(1);

	//for (int i = 0; i < 300; i++)
	//{
	//	myHeap.Insert(i + 10);
	//}

	myHeap.Print();

	return EXIT_SUCCESS;
}