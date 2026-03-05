#pragma once
#include "node.cpp"
#include <stdexcept>
#include <vector>

// ─────────────────────────────────────────────────────────────────────────────
//  XOR Linked List
//  Key identity:  A ^ B ^ B = A
//
//  Given a current node and the address of the node you *came from* (prev_addr),
//  the address of the next node is:
//      next_addr = current->xor_val ^ prev_addr
//
//  This works in both directions:
//    Forward  : prev_addr starts at 0 (nullptr), moves right
//    Backward : prev_addr starts at 0 (nullptr), moves left from tail
// ─────────────────────────────────────────────────────────────────────────────

// Helper: cast a Node pointer to a uintptr_t integer
inline uintptr_t ptr_to_int(Node* p) {
    return reinterpret_cast<uintptr_t>(p);
}

// Helper: cast a uintptr_t integer back to a Node pointer
inline Node* int_to_ptr(uintptr_t n) {
    return reinterpret_cast<Node*>(n);
}

class XORLinkedList {
public:
    // ── Construction / Destruction ────────────────────────────────────────
    XORLinkedList();
    ~XORLinkedList();

    // ── Mutation ─────────────────────────────────────────────────────────
    void append(int value);        // insert at tail  — O(1) with tail pointer
    void prepend(int value);       // insert at head  — O(1)
    bool remove(int value);        // delete first node whose value matches — O(n)

    // ── Query ─────────────────────────────────────────────────────────────
    bool   contains(int value) const;  // O(n)
    int    size()    const;            // O(1)  — maintained via counter
    bool   empty()   const;

    // ── Traversal helpers (return ordered copies for easy testing) ────────
    std::vector<int> to_vector_forward()  const;  // head → tail
    std::vector<int> to_vector_backward() const;  // tail → head

private:
    Node* head_;
    Node* tail_;
    int   size_;
};
