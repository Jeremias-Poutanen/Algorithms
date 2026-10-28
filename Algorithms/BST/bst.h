#pragma once
#include "bstnode.h"

class BST
{
public:
	BST() { pRoot = nullptr; }

	bool IsEmpty() { return pRoot == nullptr; }
	void Insert(int key);

	void Print() { Print(pRoot, 0); }
	bool Find(int key);
	bool Delete(int key);
	int CountNodes() { return CountNodes(pRoot); }
	int CountLeaves() { return CountLeaves(pRoot); }

private:
	BSTNode* pRoot;

	// Recursive helpers that work on any subtree
	void Print(BSTNode* pNode, int depth);
	int CountNodes(BSTNode* pNode);
	int CountLeaves(BSTNode* pNode);
	void DeleteTree(BSTNode* pNode);
};