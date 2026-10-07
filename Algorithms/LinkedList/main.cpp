#include "LinkedList.h"
#include <iostream>

int main()
{
	LinkedList ll;	// Calls constructor

	std::cout << "IsEmpty(): " << ll.IsEmpty() << std::endl;

	for(int i = 1; i < 100; i++)
	{
		ll.Insert(i);
	}

	// for (int i = 1; i < 100; i++)
	// {
	//	   ll.InsertEnd(i);
	// }

	std::cout << "Find(42): " << ll.Find(42) << std::endl;
	std::cout << "Find(66): " << ll.Find(66) << std::endl;
	std::cout << "Find(100): " << ll.Find(100) << std::endl;

	std::cout << "Delete(77): " << ll.Delete(77) << std::endl;
	std::cout << "Delete(21): " << ll.Delete(21) << std::endl;
	std::cout << "Delete(-1): " << ll.Delete(-1) << std::endl;

	std::cout << "IsEmpty(): " << ll.IsEmpty() << std::endl;

	for (int i = 1; i < 100; i++)
	{
		ll.Delete(i);
	}

	std::cout << "IsEmpty(): " << ll.IsEmpty() << std::endl;

	return EXIT_SUCCESS;
}