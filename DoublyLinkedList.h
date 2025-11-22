#pragma once
#include <memory>
#include <stdexcept>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T value;
        std::unique_ptr<Node> next;
        Node* prev = nullptr;

        Node(const T& v) : value(v) {}
        Node(T&& v) : value(std::move(v)) {}
    };

    std::unique_ptr<Node> head;
    Node* tail = nullptr;
    size_t count = 0;

public:
    class Iterator {
    private:
        Node* current;

    public:
        Iterator(Node* ptr) : current(ptr) {}

        T& operator*() { return current->value; }
        T* operator->() { return &current->value; }

        Iterator& operator++() {
            if (current) current = current->next.get();
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp(*this);
            ++(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const {
            return current == other.current;
        }
        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }
    };


    class ReverseIterator {
    private:
        Node* current;

    public:
        ReverseIterator(Node* ptr) : current(ptr) {}

        T& operator*() { return current->value; }

        ReverseIterator& operator++() {
            if (current) current = current->prev;
            return *this;
        }

        bool operator==(const ReverseIterator& other) const {
            return current == other.current;
        }
        bool operator!=(const ReverseIterator& other) const {
            return !(*this == other);
        }
    };

    DoublyLinkedList() = default;

    DoublyLinkedList(DoublyLinkedList&& other) noexcept
        : head(std::move(other.head)),
          tail(other.tail),
          count(other.count) 
    {
        other.tail = nullptr;
        other.count = 0;
    }


    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
        if (this != &other) {
            head = std::move(other.head);
            tail = other.tail;
            count = other.count;

            other.tail = nullptr;
            other.count = 0;
        }
        return *this;
    }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    size_t size() const { return count; }

    bool empty() const { return count == 0; }

    void push_back(const T& value) {
        auto newNode = std::make_unique<Node>(value);

        if (!head) {
            tail = newNode.get();
            head = std::move(newNode);
        } else {
            newNode->prev = tail;
            tail->next = std::move(newNode);
            tail = tail->next.get();
        }
        ++count;
    }

    void push_back(T&& value) {
        auto newNode = std::make_unique<Node>(std::move(value));

        if (!head) {
            tail = newNode.get();
            head = std::move(newNode);
        } else {
            newNode->prev = tail;
            tail->next = std::move(newNode);
            tail = tail->next.get();
        }
        ++count;
    }

    void push_front(const T& value) {
        auto newNode = std::make_unique<Node>(value);

        newNode->next = std::move(head);
        newNode->prev = nullptr;

        if (newNode->next)
            newNode->next->prev = newNode.get();
        else
            tail = newNode.get();

        head = std::move(newNode);
        ++count;
    }

    void push_front(T&& value) {
        auto newNode = std::make_unique<Node>(std::move(value));

        newNode->next = std::move(head);
        newNode->prev = nullptr;

        if (newNode->next)
            newNode->next->prev = newNode.get();
        else
            tail = newNode.get();

        head = std::move(newNode);
        ++count;
    }

    
    void insert(size_t index, const T& value) {
        if (index > count) throw std::out_of_range("index out of range");

        if (index == 0) {
            push_front(value);
            return;
        }

        if (index == count) {
            push_back(value);
            return;
        }

        Node* cur = head.get();
        for (size_t i = 0; i < index - 1; i++) cur = cur->next.get();

        auto newNode = std::make_unique<Node>(value);

        newNode->next = std::move(cur->next);
        newNode->prev = cur;

        if (newNode->next)
            newNode->next->prev = newNode.get();

        cur->next = std::move(newNode);
        ++count;
    }

    void erase(size_t index) {
        if (index >= count) throw std::out_of_range("index out of range");

        if (index == 0) {
            head = std::move(head->next);
            if (head) head->prev = nullptr;
            else tail = nullptr;
            --count;
            return;
        }

        Node* cur = head.get();
        for (size_t i = 0; i < index - 1; i++) cur = cur->next.get();

        auto toDelete = std::move(cur->next);

        cur->next = std::move(toDelete->next);

        if (cur->next)
            cur->next->prev = cur;
        else
            tail = cur;

        --count;
    }

    T& operator[](size_t index) {
        if (index >= count) throw std::out_of_range("index out of range");

        Node* cur = head.get();
        for (size_t i = 0; i < index; i++) cur = cur->next.get();
        return cur->value;
    }

    const T& operator[](size_t index) const {
        if (index >= count) throw std::out_of_range("index out of range");

        Node* cur = head.get();
        for (size_t i = 0; i < index; i++) cur = cur->next.get();
        return cur->value;
    }

    Iterator begin() { return Iterator(head.get()); }
    Iterator end() { return Iterator(nullptr); }

    ReverseIterator rbegin() { return ReverseIterator(tail); }
    ReverseIterator rend() { return ReverseIterator(nullptr); }
};

