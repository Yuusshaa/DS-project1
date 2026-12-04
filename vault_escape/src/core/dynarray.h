#pragma once

#include <stdexcept>

template <typename T>
class Vec {
public:
    Vec() : data_(new T[8]), count_(0), capacity_(8) {}

    Vec(const Vec& other) : data_(new T[other.capacity_]), count_(other.count_), capacity_(other.capacity_) {
        try {
            for (int i = 0; i < count_; ++i) {
                data_[i] = other.data_[i];
            }
        } catch (...) {
            delete[] data_;
            throw;
        }
    }

    Vec& operator=(const Vec& other) {
        if (this != &other) {
            Vec copy(other);
            swap(copy);
        }
        return *this;
    }

    ~Vec() {
        delete[] data_;
    }

    void push(const T& item) {
        T copy(item);
        if (count_ == capacity_) {
            reserve(capacity_ * 2);
        }
        data_[count_] = copy;
        ++count_;
    }

    T pop() {
        if (empty()) {
            return T();
        }
        T value(data_[count_ - 1]);
        --count_;
        return value;
    }

    T& back() {
        if (empty()) {
            throw std::out_of_range("Vec::back on empty Vec");
        }
        return data_[count_ - 1];
    }

    const T& back() const {
        if (empty()) {
            throw std::out_of_range("Vec::back on empty Vec");
        }
        return data_[count_ - 1];
    }

    T& operator[](int i) {
        checkIndex(i);
        return data_[i];
    }

    const T& operator[](int i) const {
        checkIndex(i);
        return data_[i];
    }

    int size() const {
        return count_;
    }

    bool empty() const {
        return count_ == 0;
    }

    void clear() {
        count_ = 0;
    }

    void assign(int n, const T& value) {
        if (n < 0) {
            throw std::invalid_argument("Vec::assign size cannot be negative");
        }
        T copy(value);
        reserveFor(n);
        for (int i = 0; i < n; ++i) {
            data_[i] = copy;
        }
        count_ = n;
    }

    void resize(int n, const T& fill) {
        if (n < 0) {
            throw std::invalid_argument("Vec::resize size cannot be negative");
        }
        if (n <= count_) {
            count_ = n;
            return;
        }
        T copy(fill);
        reserveFor(n);
        for (int i = count_; i < n; ++i) {
            data_[i] = copy;
        }
        count_ = n;
    }

    int indexOf(const T& value) const {
        for (int i = 0; i < count_; ++i) {
            if (data_[i] == value) {
                return i;
            }
        }
        return -1;
    }

    bool contains(const T& value) const {
        return indexOf(value) != -1;
    }

    void removeAt(int i) {
        checkIndex(i);
        for (int j = i; j + 1 < count_; ++j) {
            data_[j] = data_[j + 1];
        }
        --count_;
    }

    void insertAt(int i, const T& value) {
        if (i < 0 || i > count_) {
            throw std::out_of_range("Vec::insertAt index out of range");
        }
        T copy(value);
        if (count_ == capacity_) {
            reserve(capacity_ * 2);
        }
        for (int j = count_; j > i; --j) {
            data_[j] = data_[j - 1];
        }
        data_[i] = copy;
        ++count_;
    }

private:
    T* data_;
    int count_;
    int capacity_;

    void checkIndex(int i) const {
        if (i < 0 || i >= count_) {
            throw std::out_of_range("Vec index out of range");
        }
    }

    void reserveFor(int n) {
        if (n <= capacity_) {
            return;
        }
        int newCapacity = capacity_;
        while (newCapacity < n) {
            newCapacity *= 2;
        }
        reserve(newCapacity);
    }

    void reserve(int newCapacity) {
        T* newData = new T[newCapacity];
        try {
            for (int i = 0; i < count_; ++i) {
                newData[i] = data_[i];
            }
        } catch (...) {
            delete[] newData;
            throw;
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    void swap(Vec& other) {
        T* data = data_;
        data_ = other.data_;
        other.data_ = data;

        int count = count_;
        count_ = other.count_;
        other.count_ = count;

        int capacity = capacity_;
        capacity_ = other.capacity_;
        other.capacity_ = capacity;
    }
};

typedef Vec<int> IntList;
