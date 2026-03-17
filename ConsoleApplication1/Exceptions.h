#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <iostream>
#include <exception>

class EmptyListException : public std::exception
{
public:
    const char* what() const noexcept override;
};

template<typename T>
class SafeDoublyLinkedList
{
private:
    struct Node
    {
        T data;
        Node* prev;
        Node* next;

        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t count;

    void checkEmpty() const
    {
        if (head == nullptr)
        {
            throw EmptyListException();
        }
    }

public:
    SafeDoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~SafeDoublyLinkedList()
    {
        while (!empty())
        {
            popFront();
        }
    }

    bool empty() const
    {
        return head == nullptr;
    }

    size_t size() const
    {
        return count;
    }

    void pushBack(const T& value)
    {
        Node* newNode = new Node(value);

        if (empty())
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        count++;
    }

    void pushFront(const T& value)
    {
        Node* newNode = new Node(value);

        if (empty())
        {
            head = tail = newNode;
        }
        else
        {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }

        count++;
    }

    void popBack()
    {
        checkEmpty();

        Node* temp = tail;

        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            tail = tail->prev;
            tail->next = nullptr;
        }

        delete temp;
        count--;
    }

    void popFront()
    {
        checkEmpty();

        Node* temp = head;

        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            head = head->next;
            head->prev = nullptr;
        }

        delete temp;
        count--;
    }

    void remove(const T& value)
    {
        checkEmpty();

        Node* current = head;

        while (current)
        {
            if (current->data == value)
            {
                if (current == head)
                {
                    popFront();
                }
                else if (current == tail)
                {
                    popBack();
                }
                else
                {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                    delete current;
                    count--;
                }
                return;
            }
            current = current->next;
        }
    }

    void print() const
    {
        Node* current = head;

        while (current)
        {
            std::cout << current->data << " <-> ";
            current = current->next;
        }

        std::cout << "NULL" << std::endl;
    }
};

#endif