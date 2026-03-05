#include "xor_list.hpp"

// ─── Construction / Destruction ───────────────────────────────────────────────
XORLinkedList::XORLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

XORLinkedList::~XORLinkedList() {
    // Walk forward and delete every node to prevent memory leaks.
    uintptr_t prev = 0;
    Node* curr = head_;
    while (curr) {
        Node* next = int_to_ptr(curr->xor_val ^ prev);
        prev = ptr_to_int(curr);
        delete curr;
        curr = next;
    }
}

// ─── prepend ──────────────────────────────────────────────────────────────────
void XORLinkedList::prepend(int value) {
    Node* node = new Node(value);
    // new node's prev = null (0), next = current head
    node->xor_val = ptr_to_int(head_);

    if (head_) {
        // old head's xor_val was (0 ^ old_next); replace the 0 with new node
        head_->xor_val ^= ptr_to_int(node);
    } else {
        // list was empty — new node is also the tail
        tail_ = node;
    }
    head_ = node;
    ++size_;
}

// ─── append ───────────────────────────────────────────────────────────────────
void XORLinkedList::append(int value) {
    Node* node = new Node(value);
    // new node's prev = current tail, next = null (0)
    node->xor_val = ptr_to_int(tail_);

    if (tail_) {
        // old tail's xor_val was (prev ^ 0); replace the 0 with new node
        tail_->xor_val ^= ptr_to_int(node);
    } else {
        // list was empty — new node is also the head
        head_ = node;
    }
    tail_ = node;
    ++size_;
}

// ─── remove ───────────────────────────────────────────────────────────────────
bool XORLinkedList::remove(int value) {
    uintptr_t prev_addr = 0;
    Node* curr = head_;

    while (curr) {
        uintptr_t curr_addr = ptr_to_int(curr);
        uintptr_t next_addr = curr->xor_val ^ prev_addr;
        Node*     next      = int_to_ptr(next_addr);

        if (curr->value == value) {
            // Patch previous neighbor
            if (prev_addr) {
                Node* prev_node = int_to_ptr(prev_addr);
                // prev's xor_val = (prev_prev ^ curr); swap curr out, swap next in
                prev_node->xor_val ^= curr_addr ^ next_addr;
            } else {
                head_ = next;   // removed head
            }

            // Patch next neighbor
            if (next) {
                // next's xor_val = (curr ^ next_next); swap curr out, swap prev in
                next->xor_val ^= curr_addr ^ prev_addr;
            } else {
                tail_ = int_to_ptr(prev_addr);   // removed tail
            }

            delete curr;
            --size_;
            return true;
        }

        prev_addr = curr_addr;
        curr      = next;
    }
    return false;   // value not found
}

// ─── contains ─────────────────────────────────────────────────────────────────
bool XORLinkedList::contains(int value) const {
    uintptr_t prev = 0;
    Node* curr = head_;
    while (curr) {
        if (curr->value == value) return true;
        Node* next = int_to_ptr(curr->xor_val ^ prev);
        prev = ptr_to_int(curr);
        curr = next;
    }
    return false;
}

// ─── size / empty ─────────────────────────────────────────────────────────────
int  XORLinkedList::size()  const { return size_; }
bool XORLinkedList::empty() const { return size_ == 0; }

// ─── to_vector_forward ────────────────────────────────────────────────────────
std::vector<int> XORLinkedList::to_vector_forward() const {
    std::vector<int> result;
    uintptr_t prev = 0;
    Node* curr = head_;
    while (curr) {
        result.push_back(curr->value);
        Node* next = int_to_ptr(curr->xor_val ^ prev);
        prev = ptr_to_int(curr);
        curr = next;
    }
    return result;
}

// ─── to_vector_backward ───────────────────────────────────────────────────────
std::vector<int> XORLinkedList::to_vector_backward() const {
    std::vector<int> result;
    uintptr_t next = 0;
    Node* curr = tail_;
    while (curr) {
        result.push_back(curr->value);
        Node* prev = int_to_ptr(curr->xor_val ^ next);
        next = ptr_to_int(curr);
        curr = prev;
    }
    return result;
}
