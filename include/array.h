#pragma once

#include <object.h>


template <typename T> class ARRAY{
private:
    T *arr;
    int size;
    int capacity;


public:
    ARRAY();
    ~ARRAY();
    ARRAY(const ARRAY<T> &other);
    ARRAY<T>& operator=(const ARRAY<T> &other);

    int Size() const;
    int Capacity() const;
    bool isEmpty() const;

    T& operator[](int index);
    const T& operator[](int index) const;

    T& at(int index);
    const T& at(int index) const;

    T& Front();
    T& Back();

    void PushBack(const T &val);
    void PopBack();
    void Clear();

    void Reserve(int newCapacity);
    void Resize(int newSize);
   
    void Insert(int index, const T &val);
    void Erase(int index);
};

#include "../src/array.tpp"