#include <iostream>
#include "SimpleVector.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"

using std::cout;
using std::endl;

template <typename Container>
void runDemo(const std::string& title)
{
    cout << "=== " << title << " ===" << endl;

    Container c;

    for (int i = 0; i < 10; ++i)
        c.push_back(i);


    cout << "Start: ";
    for (size_t i = 0; i < c.size(); ++i)
        cout << c[i] << " ";
    cout << endl;

    cout << "Size: " << c.size() << endl;

    c.erase(2);
    c.erase(4);
    c.erase(6);

    cout << "After erase: ";
    for (size_t i = 0; i < c.size(); ++i)
        cout << c[i] << " ";
    cout << endl;

    c.insert(0, 10);

    cout << "After push_front(10): ";
    for (size_t i = 0; i < c.size(); ++i)
        cout << c[i] << " ";
    cout << endl;

    size_t mid = c.size() / 2;
    c.insert(mid, 20);

    cout << "After insert middle(20): ";
    for (size_t i = 0; i < c.size(); ++i)
        cout << c[i] << " ";
    cout << endl;

    c.push_back(30);

    cout << "After push_back(30): ";
    for (size_t i = 0; i < c.size(); ++i)
        cout << c[i] << " ";
    cout << endl << endl;
}

int main()
{
    runDemo<SimpleVector<int>>("SimpleVector");
    runDemo<SinglyLinkedList<int>>("SinglyLinkedList");
    runDemo<DoublyLinkedList<int>>("DoublyLinkedList");

    return 0;
}
