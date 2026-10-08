#pragma once
#include "Node.h"

template<typename T> class Stack
{
public:
	Stack() { pTop = nullptr; }
	bool IsEmpty() { return pTop == nullptr; }

	void Push(T data)
	{
		Node<T>* pNewNode = new Node<T>(data);

		pNewNode->pNext = pTop;		// New Node's next has to point to the old top Node

		pTop = pNewNode;	// Make top point to the new Node
	};

	// Calling Pop() for an empty stack is NOT recommended!
	T Pop()
	{
		if (IsEmpty()) return static_cast<T>(-1);	// If the stack is empty, just return -1

		Node<T>* pToBeDeleted = pTop;

		T value = pToBeDeleted->data;

		pTop = pToBeDeleted->pNext;

		delete pToBeDeleted;

		return value;
	};

	T Top()
	{
		if (IsEmpty()) return static_cast<T>(-1);	// If the stack is empty, just return -1

		return pTop->data;
	};

private:
	Node<T>* pTop;
};

