#pragma once
#include "clsDbLinkedList.h"

template <class T>
class clsStack {

private:
    clsDbLinkedList<T> _List;

public:
    void Push(T value) {
        _List.AddAtBeginning(value);
    }

    void Pop() {
        _List.DeleteBeginning();
    }

    // Returns T() when the stack is empty, matching GetItem's out-of-range behavior.
    T Top() const {
        return _List.GetItem(0);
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
