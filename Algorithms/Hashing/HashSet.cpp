#include <iostream>
#include "HashSet.h"

HashSet::HashSet()
{
	for(int i = 0; i < TABLE_SIZE; i++)
	{
		table[i] = nullptr;
	}
}

// Keys MUST be non-negative, as negative key would give a negative index
int HashSet::HashFunction(int key)
{
	return key % TABLE_SIZE;
}

void HashSet::Insert(int key)
{
	if(Contains(key))
	{
		return;
	}

	int index = HashFunction(key);

	Node* pNewNode = new Node(key);
	pNewNode->pNext = table[index];
	table[index] = pNewNode;
}

bool HashSet::Contains(int key)
{
	Node* pCurrent = table[HashFunction(key)];

	while(pCurrent != nullptr)
	{
		if (pCurrent->key == key)
		{
			return true;
		}

		pCurrent = pCurrent->pNext;
	}

	return false;
}

void HashSet::Print()
{
	for(int i = 0; i < TABLE_SIZE; i++)
	{
		std::cout << i << ": ";

		Node* pCurrent = table[i];

		while(pCurrent != nullptr)
		{
			std::cout << pCurrent->key << " ";
			pCurrent = pCurrent->pNext;
		}

		std::cout << std::endl;
	}
}