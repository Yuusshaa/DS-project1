#pragma once

#include "dynarray.h"

template <typename T>
class Queue {
public:
    Queue() : head_(0) {}

    void push(const T& value) {
        data_.push(value);
    }

    T pop() {
        if (empty()) {
            return T();
        }
        T value(data_[head_]);
        ++head_;
        if (head_ == data_.size()) {
            clear();
        }
        return value;
    }

    const T& front() const {
        if (empty()) {
            throw std::out_of_range("Queue::front on empty Queue");
        }
        return data_[head_];
    }

    bool empty() const {
        return head_ == data_.size();
    }

    int size() const {
        return data_.size() - head_;
    }

    const T& at(int i) const {
        if (i < 0 || i >= size()) {
            throw std::out_of_range("Queue::at index out of range");
        }
        return data_[head_ + i];
    }

    void clear() {
        data_.clear();
        head_ = 0;
    }

private:
    Vec<T> data_;
    int head_;
};
