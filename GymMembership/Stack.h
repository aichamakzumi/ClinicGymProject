#pragma once
#include <iostream>

using namespace std;

template <class T>
class Stack
{
private:
	struct Node
	{
		T data;
		Node* next;

		Node(const T& data, Node* next = nullptr) : data(data)
		{
			this->next = next;
		}
	};

	Node* top;
	int count;

	void CopyFrom(const Stack<T>& other);

public:
	Stack();
	Stack(const Stack<T>& other);
	~Stack();

	Stack<T>& operator=(const Stack<T>& other);

	void Push(const T& value);
	void Pop();
	T Top() const;

	bool IsEmpty() const;
	int GetCount() const;
	void Clear();
};

template <class T>
Stack<T>::Stack()
{
	this->top = nullptr;
	this->count = 0;
}

template <class T>
Stack<T>::Stack(const Stack<T>& other)
{
	this->top = nullptr;
	this->count = 0;
	this->CopyFrom(other);
}

template <class T>
Stack<T>::~Stack()
{
	this->Clear();
}

template <class T>
void Stack<T>::CopyFrom(const Stack<T>& other)
{
	Node* current = other.top;
	Node* last = nullptr;

	while (current != nullptr)
	{
		Node* newNode = new Node(current->data);
		if (last == nullptr)
		{
			this->top = newNode;
		}
		else
		{
			last->next = newNode;
		}
		last = newNode;
		current = current->next;
	}

	this->count = other.count;
}

template <class T>
Stack<T>& Stack<T>::operator=(const Stack<T>& other)
{
	if (this == &other)
	{
		return *this;
	}

	this->Clear();
	this->CopyFrom(other);
	return *this;
}

template <class T>
void Stack<T>::Push(const T& value)
{
	this->top = new Node(value, this->top);
	this->count++;
}

template <class T>
void Stack<T>::Pop()
{
	if (this->IsEmpty())
	{
		cout << "Stack is empty!" << endl;
		return;
	}

	Node* temp = this->top;
	this->top = this->top->next;
	delete temp;
	this->count--;
}

template <class T>
T Stack<T>::Top() const
{
	return this->top->data;
}

template <class T>
bool Stack<T>::IsEmpty() const
{
	return this->top == nullptr;
}

template <class T>
int Stack<T>::GetCount() const
{
	return this->count;
}

template <class T>
void Stack<T>::Clear()
{
	while (!this->IsEmpty())
	{
		this->Pop();
	}
}
