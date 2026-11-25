#pragma once
#include <string>
#include "WordNode.h"

const int WORD_TABLE_SIZE = 11;

class WordHashSet
{
public:
	WordHashSet();

	void Insert(const std::string& word);
	bool Contains(const std::string& word);
	void Print();

private:
	WordNode* table[WORD_TABLE_SIZE];

	int HashFunction(const std::string& word);
};