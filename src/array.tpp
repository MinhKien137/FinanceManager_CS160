#include "../include/array.h"

#include <stdexcept>

template <typename T> 
ARRAY<T>::ARRAY() : arr(nullptr), size(0), capacity(0) {}

template <typename T> 
ARRAY<T>::~ARRAY() {
    delete[] arr;
}

template <typename T> 
ARRAY<T>::ARRAY(const ARRAY<T> &other) : size(other.size), capacity(other.capacity) {
    if(capacity > 0) {
        arr = new T[capacity];
        for (int i = 0; i < size; ++i) {
            arr[i] = other.arr[i];
        }
    } else {
        arr = nullptr;
    }
}

template <typename T> 
ARRAY<T>& ARRAY<T>::operator=(const ARRAY<T> &other) {
    if (this == &other) {
        return *this;
    }
    
    T *newArr = nullptr;
    if(other.capacity > 0) {
        newArr = new T[other.capacity];
        for (int i = 0; i < other.size; ++i) {
            newArr[i] = other.arr[i];
        }
    }
    delete[] arr;
    arr = newArr;
    size = other.size;
    capacity = other.capacity;
    return *this;
}

template <typename T> 
T& ARRAY<T>::at(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index out of bounds");
    }
    return arr[index];
}

template <typename T> 
const T& ARRAY<T>::at(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index out of bounds");
    }
    return arr[index];
}

template <typename T> 
T& ARRAY<T>::Front() {
    if (size == 0) {
        throw std::out_of_range("Array is empty");
    }
    return arr[0];
}

template <typename T> 
T& ARRAY<T>::Back() {
    if (size == 0) {
        throw std::out_of_range("Array is empty");
    }
    return arr[size - 1];
}

template <typename T> 
int ARRAY<T>::Size() const {
    return size;
}

template <typename T> 
int ARRAY<T>::Capacity() const {
    return capacity;
}

template <typename T> 
bool ARRAY<T>::isEmpty() const {
    return size == 0;
}

template <typename T> 
T& ARRAY<T>::operator[](int index) {
    return arr[index];
}

template <typename T> 
const T& ARRAY<T>::operator[](int index) const {
    return arr[index];
}

template <typename T> 
void ARRAY<T>::Reserve(int newCapacity) {
    if (newCapacity <= capacity) {
        return;
    }
    T *newArr = new T[newCapacity];
    for (int i = 0; i < size; ++i) {
        newArr[i] = arr[i];
    }
    delete[] arr;
    arr = newArr;
    capacity = newCapacity;
}

template <typename T> 
void ARRAY<T>::PushBack(const T &val) {
    if (size == capacity) {
        Reserve(capacity == 0 ? 1 : capacity * 2);
    }
    arr[size++] = val;
}

template <typename T> 
void ARRAY<T>::PopBack() {
    if (size > 0) {
        --size;
    }
}

template <typename T> 
void ARRAY<T>::Clear() {
    delete[] arr;
    arr = nullptr;
    size = 0;
    capacity = 0;
}

template <typename T> 
void ARRAY<T>::Resize(int newSize) {
    if(newSize < 0) {
        return;
    }
    if (newSize > capacity) {
        Reserve(newSize);
    }
    size = newSize;
}

template <typename T> 
void ARRAY<T>::Insert(int index, const T &val) {
    if (index < 0 || index > size) {
        throw std::out_of_range("Index out of bounds");
    }
    if (size == capacity) {
        Reserve(capacity == 0 ? 1 : capacity * 2);
    }
    for (int i = size; i > index; --i) {
        arr[i] = arr[i - 1];
    }
    arr[index] = val;
    ++size;
}

template <typename T> 
void ARRAY<T>::Erase(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index out of bounds");
    }
    for (int i = index; i < size - 1; ++i) {
        arr[i] = arr[i + 1];
    }
    --size;
}