#pragma once
#include <iostream>

using namespace std;

template <class T>
class PriorityQueue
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

	Node* head;
	int count;

	void CopyFrom(const PriorityQueue<T>& other);

public:
	PriorityQueue();
	PriorityQueue(const PriorityQueue<T>& other);
	~PriorityQueue();

	PriorityQueue<T>& operator=(const PriorityQueue<T>& other);

	void Push(const T& value);
	void Pop();
	T Top() const;

	bool IsEmpty() const;
	int GetCount() const;
	void Clear();
};

template <class T>
PriorityQueue<T>::PriorityQueue()
{
	this->head = nullptr;
	this->count = 0;
}

template <class T>
PriorityQueue<T>::PriorityQueue(const PriorityQueue<T>& other)
{
	this->head = nullptr;
	this->count = 0;
	this->CopyFrom(other);
}

template <class T>
PriorityQueue<T>::~PriorityQueue()
{
	this->Clear();
}

template <class T>
void PriorityQueue<T>::CopyFrom(const PriorityQueue<T>& other)
{
	Node* current = other.head;
	Node* last = nullptr;

	while (current != nullptr)
	{
		Node* newNode = new Node(current->data);
		if (last == nullptr)
		{
			this->head = newNode;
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
PriorityQueue<T>& PriorityQueue<T>::operator=(const PriorityQueue<T>& other)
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
void PriorityQueue<T>::Push(const T& value)
{
	if (this->head == nullptr || this->head->data < value)
	{
		this->head = new Node(value, this->head);
		this->count++;
		return;
	}

	Node* current = this->head;
	while (current->next != nullptr && !(current->next->data < value))
	{
		current = current->next;
	}

	current->next = new Node(value, current->next);
	this->count++;
}

template <class T>
void PriorityQueue<T>::Pop()
{
	if (this->IsEmpty())
	{
		cout << "Queue is empty!" << endl;
		return;
	}

	Node* temp = this->head;
	this->head = this->head->next;
	delete temp;
	this->count--;
}

template <class T>
T PriorityQueue<T>::Top() const
{
	return this->head->data;
}

template <class T>
bool PriorityQueue<T>::IsEmpty() const
{
	return this->head == nullptr;
}

template <class T>
int PriorityQueue<T>::GetCount() const
{
	return this->count;
}

template <class T>
void PriorityQueue<T>::Clear()
{
	while (!this->IsEmpty())
	{
		this->Pop();
	}
}
