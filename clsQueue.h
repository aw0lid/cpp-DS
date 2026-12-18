#pragma once
#include "clsDbLinkedList.h"

template <class T>
class clsQueue {

private:
    clsDbLinkedList<T> _List;

public:
    void Enqueue(T value) {
        _List.AddAtEnd(value);
    }

    void Dequeue() {
        _List.DeleteBeginning();
    }

    // Returns T() when the queue is empty, matching GetItem's out-of-range behavior.
    T Front() const {
        return _List.GetItem(0);
    }

    // Returns T() when the queue is empty.
    T Back() const {
        if (_List.IsEmpty())
            return T();

        return _List.GetItem(_List.Size() - 1);
    }

    short Size() const {
        return _List.Size();
    }

    bool IsEmpty() const {
        return _List.IsEmpty();
    }

    void Clear() {
        _List.Clear();
    }
};
