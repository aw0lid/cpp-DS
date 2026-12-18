# CXX Foundations

A small, header-only C++ project containing a generic doubly linked list,
stack, and queue. The stack and queue are composed from the linked list; this
keeps their implementations focused on LIFO and FIFO behavior while exposing
only their respective public operations.

## Data structures

| Class | Header | Behavior |
| --- | --- | --- |
| `clsDbLinkedList<T>` | `clsDbLinkedList.h` | Doubly linked sequence with indexed access and updates |
| `clsStack<T>` | `clsStack.h` | LIFO; pushes and pops at the list head |
| `clsQueue<T>` | `clsQueue.h` | FIFO; removes from the list head and appends at the tail |

All three are templates. The stack and queue keep their linked-list member
private and do not expose list-specific operations.

## Public APIs and behavior

### `clsDbLinkedList<T>`

- Insertion: `AddAtBeginning`, `AddAtEnd`, `AddAfter`, `InsertAfter`,
  `AddBefore`
- Removal: `DeleteBeginning`, `DeleteEnd`, `DeleteItem`, `Clear`
- Access and maintenance: `GetItem`, `UpdateItem`, `Size`, `IsEmpty`,
  `Reverse`, `PrintList`

`InsertAfter(index, value)` uses a zero-based index and returns `false` when the
index is invalid. `GetItem(index)` returns a default-constructed `T` for an
invalid index. The value-based `AddAfter`, `AddBefore`, and `DeleteItem`
operations search for the first matching value; if no value is found, they
print an error message.

### `clsStack<T>`

- `Push(value)`, `Pop()`, `Top()`
- `IsEmpty()`, `Size()`, `Clear()`

`Push` adds to the top and `Pop` removes from the top. `Pop` is a no-op on an
empty stack. `Top` returns `T()` when empty, following the linked list's
out-of-range `GetItem` behavior.

### `clsQueue<T>`

- `Enqueue(value)`, `Dequeue()`, `Front()`, `Back()`
- `IsEmpty()`, `Size()`, `Clear()`

`Enqueue` adds at the back and `Dequeue` removes from the front. `Dequeue` is a
no-op on an empty queue. `Front` and `Back` return `T()` when empty.

## Complexity

Costs below follow the current implementation. `n` is the number of elements;
the list has a head pointer but no tail pointer, and indexed lookup walks from
the head.

| Operation | Complexity | Implementation detail |
| --- | --- | --- |
| List `AddAtBeginning`, `DeleteBeginning` | O(1) | Operate at the head |
| List `AddAtEnd`, `DeleteEnd` | O(n) | Traverse to the tail |
| List `AddAfter`, `AddBefore`, `DeleteItem` | O(n) | Search by value |
| List `InsertAfter`, `GetItem`, `UpdateItem` | O(n) | Traverse to the index |
| List `Size`, `IsEmpty` | O(1) | Read stored size or head |
| List `Reverse`, `Clear`, `PrintList` | O(n) | Visit the elements |
| Stack `Push`, `Pop`, `Top` | O(1) | Use the list head; `Top` reads index zero |
| Stack `Size`, `IsEmpty` | O(1) | Delegate to the list |
| Stack `Clear` | O(n) | Delete all list nodes |
| Queue `Enqueue` | O(n) | `AddAtEnd` traverses to the tail; O(1) when empty |
| Queue `Dequeue`, `Front` | O(1) | Remove/read at the list head |
| Queue `Back` | O(n) | `GetItem(Size() - 1)` traverses to the tail |
| Queue `Size`, `IsEmpty` | O(1) | Delegate to the list |
| Queue `Clear` | O(n) | Delete all list nodes |

## Usage

Include only the headers for the structures you use:

```cpp
#include "clsQueue.h"
#include "clsStack.h"
#include <iostream>
#include <string>

int main() {
    clsStack<std::string> history;
    history.Push("first");
    history.Push("second");
    std::cout << history.Top() << '\n'; // second

    clsQueue<int> jobs;
    jobs.Enqueue(10);
    jobs.Enqueue(20);
    std::cout << jobs.Front() << ' ' << jobs.Back() << '\n'; // 10 20
    jobs.Dequeue();
    std::cout << jobs.Front() << '\n'; // 20
}
```

For example, compile with:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic example.cpp -o example
```

## Implementation notes and limitations

- Each list node is allocated separately with `new` and released with `delete`.
- The linked list stores its size and accepts indices as `short`; it does not
  guard against exceeding the range of that type.
- Nodes default-construct their `T` value and then assign the inserted value.
  Consequently, stored types must be default-constructible and copy-assignable.
  Value-search operations also require `==`; `PrintList` requires `operator<<`.
- An empty `GetItem`, stack `Top`, or queue `Front`/`Back` returns `T()`, which
  cannot distinguish an empty structure from a stored default value.
- `clsDbLinkedList<T>` owns raw node pointers but does not define copy or move
  operations. Its default copying duplicates the pointer, so copying or
  assigning a list, stack, or queue can cause shared ownership and invalid
  destruction. Avoid copying these objects.

## License

See [LICENSE](LICENSE).
