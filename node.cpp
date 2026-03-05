#pragma once
#include <cstdint>   // uintptr_t

// A Node in an XOR Linked List.
// xor_val = XOR( address_of_prev, address_of_next )
// nullptr is represented as 0, so:
//   head->xor_val = 0   ^ next
//   tail->xor_val = prev ^ 0
struct Node {
    int       value;
    uintptr_t xor_val;   // stores XOR of prev and next node addresses

    explicit Node(int v) : value(v), xor_val(0) {}
};