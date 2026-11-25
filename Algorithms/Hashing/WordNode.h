#pragma once
#include <string>

class WordNode
{
public:
	std::string word;
	WordNode* pNext;

	WordNode(const std::string& value)
	{
		word = value;
		pNext = nullptr;
	}
};