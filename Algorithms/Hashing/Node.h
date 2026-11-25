#pragma once

class Node
{
public:
	int key;
	Node* pNext;

	Node(int value)
	{
		key = value;
		pNext = nullptr;
	}
};