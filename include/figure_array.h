#pragma once
#include <cstddef>
#include <stdexcept>
#include <memory>
#include <utility>

template <class T>
class Array {
private:
    std::unique_ptr<T[]> arr;
    size_t count;
    size_t capacity;

    void resize() {
        capacity = (capacity == 0) ? 1 : capacity * 2;
        std::unique_ptr<T[]> newArr = std::make_unique<T[]>(capacity);

        for (size_t i = 0; i < count; ++i) {
            newArr[i] = std::move(arr[i]);
        }
        arr = std::move(newArr);
    }

public:
    Array() : arr(nullptr), count(0), capacity(0) {}
    ~Array() = default;

    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    void add(T fig) {
        if (count == capacity) {
            resize();
        }
        arr[count++] = std::move(fig);
    }

    void remove(size_t index) {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }
        for (size_t i = index; i < count - 1; ++i) {
            arr[i] = std::move(arr[i + 1]);
        }
        --count;
    }

    size_t size() const {
        return count;
    }

    T& operator[](size_t index) {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }
        return arr[index];
    }

    const T& operator[](size_t index) const {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }
        return arr[index];
    }
};