#include <iostream>
#include "bst.h"

int main()
{
	BST bst;

	bst.Insert(5);
	bst.Insert(3);
	bst.Insert(8);
	bst.Insert(2);
	bst.Insert(4);
	bst.Insert(1);
	bst.Insert(7);
	bst.Insert(6);
	bst.Insert(9);

	std::cout << "Tree (root on the left, right subtree on top):" << std::endl;
	bst.Print();
	std::cout << std::endl;

	std::cout << "Find(4): " << (bst.Find(4)) << std::endl;
	std::cout << "Find(10): " << (bst.Find(10)) << std::endl;
	std::cout << "Number of nodes: " << bst.CountNodes() << std::endl;
	std::cout << "Number of leaves: " << bst.CountLeaves() << std::endl;

	std::cout << "Delete(3): " << (bst.Delete(3)) << std::endl;
	std::cout << "Delete(10): " << (bst.Delete(10)) << std::endl;

	std::cout << std::endl << "Tree after deletes:" << std::endl;
	bst.Print();

	return EXIT_SUCCESS;
}