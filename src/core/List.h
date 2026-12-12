#pragma once
#include "core/Exceptions.h"

template <typename T>
class List
{
private:
    T* items;
    int used;
    int capacity;

    void grow()
    {
        int newCapacity = 4;
        if (capacity > 0)
        {
            newCapacity = capacity * 2;
        }
        T* bigger = new T[newCapacity];
        for (int i = 0; i < used; i++)
        {
            bigger[i] = items[i];
        }
        delete[] items;
        items = bigger;
        capacity = newCapacity;
    }

public:
    List()
        : items(nullptr), used(0), capacity(0)
    {
    }

    List(const List& other)
        : items(nullptr), used(0), capacity(0)
    {
        for (int i = 0; i < other.used; i++)
        {
            add(other.items[i]);
        }
    }

    List& operator=(const List& other)
    {
        if (this == &other)
        {
            return *this;
        }
        clear();
        for (int i = 0; i < other.used; i++)
        {
            add(other.items[i]);
        }
        return *this;
    }

    ~List()
    {
        delete[] items;
    }

    void add(const T& item)
    {
        if (used == capacity)
        {
            grow();
        }
        items[used] = item;
        used++;
    }

    void insertAt(int index, const T& item)
    {
        if (index < 0 || index > used)
        {
            throw AppException("List index is out of range");
        }
        if (used == capacity)
        {
            grow();
        }
        for (int i = used; i > index; i--)
        {
            items[i] = items[i - 1];
        }
        items[index] = item;
        used++;
    }

    void removeAt(int index)
    {
        if (index < 0 || index >= used)
        {
            throw AppException("List index is out of range");
        }
        for (int i = index; i < used - 1; i++)
        {
            items[i] = items[i + 1];
        }
        used--;
    }

    void clear()
    {
        delete[] items;
        items = nullptr;
        used = 0;
        capacity = 0;
    }

    int indexOf(const T& item) const
    {
        for (int i = 0; i < used; i++)
        {
            if (items[i] == item)
            {
                return i;
            }
        }
        return -1;
    }

    bool contains(const T& item) const
    {
        return indexOf(item) != -1;
    }

    bool removeItem(const T& item)
    {
        int index = indexOf(item);
        if (index == -1)
        {
            return false;
        }
        removeAt(index);
        return true;
    }

    int count() const
    {
        return used;
    }

    bool isEmpty() const
    {
        return used == 0;
    }

    T& operator[](int index)
    {
        if (index < 0 || index >= used)
        {
            throw AppException("List index is out of range");
        }
        return items[index];
    }

    const T& operator[](int index) const
    {
        if (index < 0 || index >= used)
        {
            throw AppException("List index is out of range");
        }
        return items[index];
    }
};