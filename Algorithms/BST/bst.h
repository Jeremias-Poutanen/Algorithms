#pragma once
#include "bstnode.h"

class BST
{
public:
	BST() { pRoot = nullptr; }

	bool IsEmpty() { return pRoot == nullptr; }
	void Insert(int key);

private:
	BSTNode* pRoot;

};

