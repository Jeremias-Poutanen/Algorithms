#include <iostream>
#include "WordHashSet.h"

WordHashSet::WordHashSet()
{
	for(int i = 0; i < WORD_TABLE_SIZE; i++)
	{
		table[i] = nullptr;
	}
}

// Every letter is multiplied by a different power of 31, so the position of a letter matters and anagrams get different indices
int WordHashSet::HashFunction(const std::string& word)
{
	int hash = 0;

	for(char letter : word)
	{
		hash = (hash * 31 + letter) % WORD_TABLE_SIZE;
	}

	return hash;
}

void WordHashSet::Insert(const std::string& word)
{
	if(Contains(word))
	{
		return;
	}

	int index = HashFunction(word);

	WordNode* pNewNode = new WordNode(word);
	pNewNode->pNext = table[index];
	table[index] = pNewNode;
}

bool WordHashSet::Contains(const std::string& word)
{
	WordNode* pCurrent = table[HashFunction(word)];

	while(pCurrent != nullptr)
	{
		if(pCurrent->word == word)
		{
			return true;
		}

		pCurrent = pCurrent->pNext;
	}

	return false;
}

void WordHashSet::Print()
{
	for(int i = 0; i < WORD_TABLE_SIZE; i++)
	{
		std::cout << i << ": ";

		WordNode* pCurrent = table[i];

		while(pCurrent != nullptr)
		{
			std::cout << pCurrent->word << " ";
			pCurrent = pCurrent->pNext;
		}

		std::cout << std::endl;
	}
}