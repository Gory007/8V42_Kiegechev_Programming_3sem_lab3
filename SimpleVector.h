#ifndef SIMPLE_VECTOR_H
#define SIMPLE_VECTOR_H

#include <memory>
#include <cstddef>
#include <utility>
#include <stdexcept>
#include <algorithm>

template<typename T>
class SimpleVector {
public:
    class iterator {
    public:
        using value_type = T;
        using pointer = T*;
        using reference = T&;

        iterator() : ptr_(nullptr) {}
        explicit iterator(pointer p) : ptr_(p) {}

        reference operator*() const { return *ptr_; }
        pointer operator->() const { return ptr_; }

        iterator& operator++() { ++ptr_; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++ptr_; return tmp; }

        bool operator==(const iterator& o) const { return ptr_ == o.ptr_; }
        bool operator!=(const iterator& o) const { return ptr_ != o.ptr_; }

    private:
        pointer ptr_;
    };

    SimpleVector() noexcept : size_(0), capacity_(0), data_(nullptr) {}

    explicit SimpleVector(std::size_t n) : size_(n), capacity_(n), data_(allocate(n)) {
        for (std::size_t i = 0; i < n; ++i) new (&data_[i]) T();
    }

    ~SimpleVector() { destroy_all(); }

    SimpleVector(SimpleVector&& other) noexcept
        : size_(other.size_), capacity_(other.capacity_), data_(std::move(other.data_)) {
        other.size_ = 0;
        other.capacity_ = 0;
    }

    SimpleVector& operator=(SimpleVector&& other) noexcept {
        if (this != &other) {
            destroy_all();
            data_ = std::move(other.data_);
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    SimpleVector(const SimpleVector&) = delete;
    SimpleVector& operator=(const SimpleVector&) = delete;

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    T& operator[](std::size_t idx) {
        if (idx >= size_) throw std::out_of_range("SimpleVector: index out of range");
        return data_[idx];
    }
    const T& operator[](std::size_t idx) const {
        if (idx >= size_) throw std::out_of_range("SimpleVector: index out of range");
        return data_[idx];
    }

    
    iterator begin() noexcept { return iterator(data_.get()); }
    iterator end() noexcept { return iterator(data_.get() + size_); }

    
    void push_back(const T& value) {
        ensure_capacity_for_one();
        new (&data_[size_]) T(value);
        ++size_;
    }
    void push_back(T&& value) {
        ensure_capacity_for_one();
        new (&data_[size_]) T(std::move(value));
        ++size_;
    }

    
    std::size_t insert(std::size_t pos, const T& value) {
        if (pos > size_) throw std::out_of_range("SimpleVector: insert pos out of range");
        ensure_capacity_for_one();
        for (std::size_t i = size_; i > pos; --i) {
            new (&data_[i]) T(std::move(data_[i-1]));
            data_[i-1].~T();
        }
        new (&data_[pos]) T(value);
        ++size_;
        return pos;
    }
    std::size_t insert(std::size_t pos, T&& value) {
        if (pos > size_) throw std::out_of_range("SimpleVector: insert pos out of range");
        ensure_capacity_for_one();
        for (std::size_t i = size_; i > pos; --i) {
            new (&data_[i]) T(std::move(data_[i-1]));
            data_[i-1].~T();
        }
        new (&data_[pos]) T(std::move(value));
        ++size_;
        return pos;
    }

    
    void erase(std::size_t pos) {
        if (pos >= size_) throw std::out_of_range("SimpleVector: erase pos out of range");
        data_[pos].~T();
        for (std::size_t i = pos; i + 1 < size_; ++i) {
            new (&data_[i]) T(std::move(data_[i+1]));
            data_[i+1].~T();
        }
        --size_;
    }

    
    void reserve(std::size_t new_cap) {
        if (new_cap <= capacity_) return;
        auto new_storage = allocate(new_cap);
        for (std::size_t i = 0; i < size_; ++i) {
            new (&new_storage[i]) T(std::move(data_[i]));
            data_[i].~T();
        }
        data_ = std::move(new_storage);
        capacity_ = new_cap;
    }

private:
    std::size_t size_;
    std::size_t capacity_;
    std::unique_ptr<T[]> data_;

    static constexpr double GROWTH_FACTOR = 1.5;

    static std::unique_ptr<T[]> allocate(std::size_t n) {
        if (n == 0) return nullptr;
        return std::unique_ptr<T[]>(new T[n]);
    }

    void ensure_capacity_for_one() {
        if (size_ + 1 <= capacity_) return;
        std::size_t new_cap = (capacity_ == 0) ? 1 : static_cast<std::size_t>(capacity_ * GROWTH_FACTOR);
        if (new_cap <= capacity_) new_cap = capacity_ + 1;
        reserve(new_cap);
    }

    void destroy_all() noexcept {
        if (data_) {
            for (std::size_t i = 0; i < size_; ++i) data_[i].~T();
            data_.reset();
        }
        size_ = 0;
        capacity_ = 0;
    }
};

#endif // SIMPLE_VECTOR_H
