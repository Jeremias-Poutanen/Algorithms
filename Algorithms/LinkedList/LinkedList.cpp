#include "LinkedList.h"
#include <iostream>

bool LinkedList::IsEmpty()
{
	return this->pHead == nullptr;
}

void LinkedList::Insert(int value)
{
	if(IsEmpty())
	{
		// The list is empty, so just add one node and update pHead
		// Create the new node:
		Node* pNewNode = new Node(value);

		this->pHead = pNewNode;
	}
	else
	{
		// List is not empty
		// Create the new node:
		Node* pNewNode = new Node(value);

		// Set new node's pNext to equal pHead:
		pNewNode->pNext = pHead;

		// Set pHead to point to the new node
		pHead = pNewNode;
	}
}

void LinkedList::InsertEnd(int value)
{
	if (IsEmpty())
	{
		// The list is empty, so just add one node and update pHead
		// Create the new node:
		Node* pNewNode = new Node(value);

		this->pHead = pNewNode;
	}
	else
	{
		// List is not empty
		// Create the new node:
		Node* pNewNode = new Node(value);

		// Set new node's pNext to null pointer:
		pNewNode->pNext = nullptr;

		// Find the current last node 
		Node* pTmp = this->pHead;
		while (pTmp->pNext != nullptr)
		{
			pTmp = pTmp->pNext;
		}

		// Set pHead of the current last node to the new node
		pTmp->pNext = pNewNode;
	}
}

void LinkedList::Print()
{
	Node* pTmp = this->pHead;

	while(pTmp != nullptr)
	{
		std::cout << pTmp->data << std::endl;
		pTmp = pTmp->pNext;
	}
}

bool LinkedList::Find(int value)
{
	Node* pTmp = this->pHead;

	while(pTmp != nullptr)
	{
		if(pTmp->data == value)
		{
			return true;
		}

		pTmp = pTmp->pNext;
	}

	return false;
}

bool LinkedList::Delete(int value)
{
	Node* pTmp = this->pHead;
	Node* pPrev = nullptr;

	while(pTmp != nullptr)
	{
		if(pTmp->data == value)
		{
			if(pPrev != nullptr)
			{
				pPrev->pNext = pTmp->pNext;
			}
			else
			{
				pHead = pTmp->pNext;
			}

			delete pTmp;

			return true;
		}

		pPrev = pTmp;
		pTmp = pTmp->pNext;
	}

	return false;
}