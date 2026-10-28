#include <iostream>
#include <string>
#include "bst.h"

// This inserts smaller values left,
// and EQUAL or greater values right
void BST::Insert(int key)
{
	BSTNode* pNewNode = new BSTNode(key);

	if(IsEmpty())
	{
		pRoot = pNewNode;
		return;
	}
	else
	{
		// Tree is NOT empty
		BSTNode* pCurrent = pRoot;
		BSTNode* pCandidate = pRoot;

		while(pCandidate != nullptr)
		{
			pCurrent = pCandidate;

			if (pNewNode->key < pCurrent->key)
			{
				pCandidate = pCurrent->pLeft;
			}
			else
			{
				pCandidate = pCurrent->pRight;
			}
		}

		// Check which direction we need to put the new node
		if(pNewNode->key < pCurrent->key)
		{
			pCurrent->pLeft = pNewNode;
		}
		else
		{
			pCurrent->pRight = pNewNode;
		}
	}
}

// Prints the tree sideways
// the root is on the left, the right subtree above it and the left subtree below it
void BST::Print(BSTNode* pNode, int depth)
{
	if(pNode == nullptr)
	{
		return;
	}

	Print(pNode->pRight, depth + 1);
	std::cout << std::string(depth * 4, ' ') << pNode->key << std::endl;
	Print(pNode->pLeft, depth + 1);
}

bool BST::Find(int key)
{
	BSTNode* pCurrent = pRoot;

	while(pCurrent != nullptr)
	{
		if(key == pCurrent->key)
		{
			return true;
		}
		else if(key < pCurrent->key)
		{
			pCurrent = pCurrent->pLeft;
		}
		else
		{
			pCurrent = pCurrent->pRight;
		}
	}

	return false;
}

int BST::CountNodes(BSTNode* pNode)
{
	if(pNode == nullptr)
	{
		return 0;
	}

	return CountNodes(pNode->pLeft) + CountNodes(pNode->pRight) + 1;
}

int BST::CountLeaves(BSTNode* pNode)
{
	if(pNode == nullptr)
	{
		return 0;
	}

	// A leaf has no children
	if(pNode->pLeft == nullptr && pNode->pRight == nullptr)
	{
		return 1;
	}

	return CountLeaves(pNode->pLeft) + CountLeaves(pNode->pRight);
}

// Finds the first node with the given key and removes it from the tree
// Returns true if a node was deleted, false if the key was not found
bool BST::Delete(int key)
{
	// 1. Find the node to delete, and remember its parent
	BSTNode* pParent = nullptr;
	BSTNode* pCurrent = pRoot;

	while(pCurrent != nullptr && pCurrent->key != key)
	{
		pParent = pCurrent;

		if(key < pCurrent->key)
		{
			pCurrent = pCurrent->pLeft;
		}
		else
		{
			pCurrent = pCurrent->pRight;
		}
	}

	if(pCurrent == nullptr)
	{
		return false;	// Key not found
	}

	// 2. Two children: replace the key with the smallest key in the right subtree
	if(pCurrent->pLeft != nullptr && pCurrent->pRight != nullptr)
	{
		// The smallest key is found by going right once and then left as far as possible
		BSTNode* pMinParent = pCurrent;
		BSTNode* pMin = pCurrent->pRight;

		while(pMin->pLeft != nullptr)
		{
			pMinParent = pMin;
			pMin = pMin->pLeft;
		}

		// Copy the smallest key into the node we are "deleting"
		pCurrent->key = pMin->key;

		// Remove the smallest node, but it may have a right subtree
		// Those keys are all larger, so the subtree moves one step up
		if(pMinParent == pCurrent)
		{
			pMinParent->pRight = pMin->pRight;	// pMin was the direct right child
		}
		else
		{
			pMinParent->pLeft = pMin->pRight;	// pMin was a left child further down
		}

		delete pMin;
		return true;
	}

	// 3. Zero or one child: the parent's link is replaced with the only child (or nullptr)
	BSTNode* pChild = (pCurrent->pLeft != nullptr) ? pCurrent->pLeft : pCurrent->pRight;

	if(pParent == nullptr)
	{
		pRoot = pChild;	// Deleting the root
	}
	else if(pParent->pLeft == pCurrent)
	{
		pParent->pLeft = pChild;
	}
	else
	{
		pParent->pRight = pChild;
	}

	delete pCurrent;
	return true;
}