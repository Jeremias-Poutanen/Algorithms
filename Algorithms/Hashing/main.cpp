#include <iostream>
#include <cstdlib>
#include "HashSet.h"
#include "WordHashSet.h"

int main()
{
	// *** TASK 10.1 ***
	std::cout << "*** TASK 10.1 ***" << std::endl << std::endl;

	HashSet hashSet;

	// Contains duplicates and collisions
	int data[] = { 15, 25, 7, 42, 5, 17, 35, 12, 3, 22, 100, 15, 7 };
	const int intCount = sizeof(data) / sizeof(data[0]);

	std::cout << "Inserting: ";
	for(int i = 0; i < intCount; i++)
	{
		std::cout << data[i] << " ";
		hashSet.Insert(data[i]);
	}

	std::cout << std::endl;
	hashSet.Print();

	std::cout << std::endl;
	std::cout << "Contains(25): " << hashSet.Contains(25) << std::endl;
	std::cout << "Contains(22): " << hashSet.Contains(22) << std::endl;
	std::cout << "Contains(99): " << hashSet.Contains(99) << std::endl;


	// *** TASK 10.2 ***
	std::cout << std::endl << std::endl << "*** TASK 10.2 ***" << std::endl << std::endl;

	WordHashSet wordSet;

	// Contains duplicates, collisions and anagrams
	std::string words[] = { "table", "chair", "choir", "maple", "cable", "chain", "train", "tears", "stare", "rates", "table" };
	const int wordCount = sizeof(words) / sizeof(words[0]);

	std::cout << "Inserting: ";
	for(int i = 0; i < wordCount; i++)
	{
		std::cout << words[i] << " ";
		wordSet.Insert(words[i]);
	}

	std::cout << std::endl;
	wordSet.Print();

	std::cout << std::endl;
	std::cout << "Contains(maple): " << wordSet.Contains("maple") << std::endl;
	std::cout << "Contains(rates): " << wordSet.Contains("rates") << std::endl;
	std::cout << "Contains(aster): " << wordSet.Contains("aster") << std::endl;
	std::cout << "Contains(apple): " << wordSet.Contains("apple") << std::endl;

	return EXIT_SUCCESS;
}