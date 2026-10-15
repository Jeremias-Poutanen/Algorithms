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

			if(pNewNode->key < pCurrent->key)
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