#pragma once
#include "Node.h"

// Should use prime numbers for better results
const int TABLE_SIZE = 10;

class HashSet
{
public:
	HashSet();

	void Insert(int key);
	bool Contains(int key);
	void Print();

private:
	Node* table[TABLE_SIZE];

	int HashFunction(int key);
};