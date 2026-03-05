# XOR Linked List

A memory-efficient doubly linked list where each node stores a **single pointer field** — the XOR of the previous and next node addresses — instead of two separate `prev`/`next` pointers.

## How it works

$$\text{xor\_val} = \text{addr}(\text{prev}) \oplus \text{addr}(\text{next})$$

To move from a current node (knowing where you came from):

$$\text{next} = \text{xor\_val} \oplus \text{addr}(\text{prev})$$

Because $A \oplus B \oplus B = A$, this works in both directions. `nullptr` is treated as `0`.

## Files

| File | Description |
|---|---|
| `node.cpp` | `Node` struct with `int value` and `uintptr_t xor_val` |
| `xor_list.hpp` | `XORLinkedList` class declaration |
| `xor_list.cpp` | Full implementation |
| `test.cpp` | 15-test suite (no external dependencies) |

## API

```cpp
XORLinkedList l;

l.append(42);          // insert at tail  — O(1)
l.prepend(7);          // insert at head  — O(1)
l.remove(42);          // remove first match — O(n), returns bool
l.contains(7);         // O(n), returns bool
l.size();              // O(1)
l.empty();             // O(1)
l.to_vector_forward(); // head → tail as std::vector<int>
l.to_vector_backward();// tail → head as std::vector<int>
```

## Build & run tests

```bash
g++ -std=c++17 -Wall -Wextra -o test test.cpp xor_list.cpp && ./test
```

### With AddressSanitizer (recommended)

```bash
g++ -std=c++17 -fsanitize=address,undefined -o test_asan test.cpp xor_list.cpp && ./test_asan
```
