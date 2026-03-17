#include <iostream>
#include "Exceptions.h"

int main()
{
    setlocale(LC_ALL, "Russian");

    SafeDoublyLinkedList<int> list;

    list.pushBack(1);
    list.pushBack(2);
    list.pushFront(0);
    list.print();

    list.popFront();
    list.popBack();
    list.print();

    list.popBack();

    try
    {
        list.popBack();
    }
    catch (const EmptyListException& e)
    {
        std::cout << e.what() << std::endl;
    }

    return 0;
}