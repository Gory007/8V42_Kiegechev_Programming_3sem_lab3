#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <memory>
#include <cstddef>
#include <stdexcept>
#include <utility>

template<typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        std::unique_ptr<Node> next;

        Node(const T& v) : data(v), next(nullptr) {}
        Node(T&& v) : data(std::move(v)), next(nullptr) {}
    };

public:
    class iterator {
    public:
        using value_type = T;
        using pointer = T*;
        using reference = T&;

        iterator(Node* ptr) : node(ptr) {}

        reference operator*() const { return node->data; }
        pointer operator->() const { return &node->data; }

        iterator& operator++() {
            node = node->next.get();
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            node = node->next.get();
            return tmp;
        }

        bool operator==(const iterator& other) const { return node == other.node; }
        bool operator!=(const iterator& other) const { return node != other.node; }

    private:
        Node* node;
    };

    
    SinglyLinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    ~SinglyLinkedList() { clear(); }

    
    SinglyLinkedList(SinglyLinkedList&& other) noexcept
        : head(std::move(other.head)), tail(other.tail), sz(other.sz) {
        other.tail = nullptr;
        other.sz = 0;
    }

    
    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head = std::move(other.head);
            tail = other.tail;
            sz = other.sz;

            other.tail = nullptr;
            other.sz = 0;
        }
        return *this;
    }

    
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    
    std::size_t size() const noexcept { return sz; }
    bool empty() const noexcept { return sz == 0; }

    iterator begin() { return iterator(head.get()); }
    iterator end() { return iterator(nullptr); }

    
    T& operator[](std::size_t index) {
        if (index >= sz) throw std::out_of_range("SinglyLinkedList: index out of range");
        Node* curr = head.get();
        for (std::size_t i = 0; i < index; ++i) curr = curr->next.get();
        return curr->data;
    }

    const T& operator[](std::size_t index) const {
        if (index >= sz) throw std::out_of_range("SinglyLinkedList: index out of range");
        Node* curr = head.get();
        for (std::size_t i = 0; i < index; ++i) curr = curr->next.get();
        return curr->data;
    }

    
    void push_back(const T& value) {
        auto newNode = std::make_unique<Node>(value);
        push_back_internal(std::move(newNode));
    }

    void push_back(T&& value) {
        auto newNode = std::make_unique<Node>(std::move(value));
        push_back_internal(std::move(newNode));
    }

    
    void insert(std::size_t pos, const T& value) {
        insert_impl(pos, std::make_unique<Node>(value));
    }

    void insert(std::size_t pos, T&& value) {
        insert_impl(pos, std::make_unique<Node>(std::move(value)));
    }

    
    void erase(std::size_t pos) {
        if (pos >= sz) throw std::out_of_range("SinglyLinkedList: erase pos out of range");

        if (pos == 0) {
            head = std::move(head->next);
            if (!head) tail = nullptr;
        } else {
            Node* prev = head.get();
            for (std::size_t i = 0; i < pos - 1; ++i) prev = prev->next.get();

            auto toDelete = std::move(prev->next);
            prev->next = std::move(toDelete->next);
            if (!prev->next) tail = prev;
        }

        --sz;
    }

    
    void clear() {
        while (head) head = std::move(head->next);
        tail = nullptr;
        sz = 0;
    }

private:
    std::unique_ptr<Node> head;
    Node* tail;
    std::size_t sz;

    void push_back_internal(std::unique_ptr<Node> newNode) {
        Node* raw = newNode.get();
        if (!head) {
            head = std::move(newNode);
            tail = raw;
        } else {
            tail->next = std::move(newNode);
            tail = raw;
        }
        ++sz;
    }

    void insert_impl(std::size_t pos, std::unique_ptr<Node> newNode) {
        if (pos > sz) throw std::out_of_range("SinglyLinkedList: insert pos out of range");

        Node* raw = newNode.get();

        if (pos == 0) {
            newNode->next = std::move(head);
            head = std::move(newNode);
            if (sz == 0) tail = raw;
        } else {
            Node* prev = head.get();
            for (std::size_t i = 0; i < pos - 1; ++i) prev = prev->next.get();

            newNode->next = std::move(prev->next);
            prev->next = std::move(newNode);
            if (!prev->next->next) tail = raw;
        }
        ++sz;
    }
};

#endif // SINGLY_LINKED_LIST_H
