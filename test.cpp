// test.cpp — Test suite for XORLinkedList
//
// Compile & run:
//   g++ -std=c++17 -Wall -o test test.cpp xor_list.cpp && ./test
//
// Uses a minimal hand-rolled runner (no external deps).

#include "xor_list.hpp"
#include <cassert>
#include <iostream>
#include <sstream>

// ─── Tiny test runner ─────────────────────────────────────────────────────────
static int passed = 0, failed = 0;

#define EXPECT_EQ(a, b)                                                     \
    do {                                                                    \
        if ((a) == (b)) {                                                   \
            ++passed;                                                       \
        } else {                                                            \
            ++failed;                                                       \
            std::cerr << "  FAIL  " << __FILE__ << ":" << __LINE__         \
                      << "  expected " << (b) << "  got " << (a) << "\n";  \
        }                                                                   \
    } while (0)

#define EXPECT_TRUE(expr)  EXPECT_EQ(!!(expr), true)
#define EXPECT_FALSE(expr) EXPECT_EQ(!!(expr), false)

void run_test(const char* name, void(*fn)()) {
    std::cout << "[TEST] " << name << " ... ";
    int before = failed;
    fn();
    std::cout << (failed == before ? "PASS" : "FAIL") << "\n";
}
// ─────────────────────────────────────────────────────────────────────────────


// ── 1. Empty list ─────────────────────────────────────────────────────────────
void test_empty_list() {
    XORLinkedList l;
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0);
    EXPECT_FALSE(l.contains(42));
    EXPECT_EQ(l.to_vector_forward().size(),  (size_t)0);
    EXPECT_EQ(l.to_vector_backward().size(), (size_t)0);
    // remove on empty list returns false, no crash
    EXPECT_FALSE(l.remove(1));
}

// ── 2. Single element ─────────────────────────────────────────────────────────
void test_single_element() {
    XORLinkedList l;
    l.append(10);

    EXPECT_FALSE(l.empty());
    EXPECT_EQ(l.size(), 1);
    EXPECT_TRUE(l.contains(10));
    EXPECT_FALSE(l.contains(99));

    auto fwd = l.to_vector_forward();
    auto bwd = l.to_vector_backward();
    EXPECT_EQ(fwd.size(), (size_t)1);
    EXPECT_EQ(fwd[0], 10);
    EXPECT_EQ(bwd[0], 10);           // single element: same in both directions
}

// ── 3. Append multiple — forward traversal matches insertion order ─────────────
void test_append_forward_traversal() {
    XORLinkedList l;
    l.append(1);
    l.append(2);
    l.append(3);
    l.append(4);

    auto v = l.to_vector_forward();
    EXPECT_EQ((int)v.size(), 4);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_EQ(v[2], 3);
    EXPECT_EQ(v[3], 4);
}

// ── 4. Backward traversal is the reverse of forward ───────────────────────────
void test_backward_traversal() {
    XORLinkedList l;
    l.append(1);
    l.append(2);
    l.append(3);
    l.append(4);

    auto fwd = l.to_vector_forward();
    auto bwd = l.to_vector_backward();

    EXPECT_EQ(fwd.size(), bwd.size());
    for (size_t i = 0; i < fwd.size(); ++i)
        EXPECT_EQ(fwd[i], bwd[fwd.size() - 1 - i]);
}

// ── 5. Prepend — elements appear in reverse-insertion order forwards ───────────
void test_prepend() {
    XORLinkedList l;
    l.prepend(3);
    l.prepend(2);
    l.prepend(1);

    auto v = l.to_vector_forward();
    EXPECT_EQ((int)v.size(), 3);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_EQ(v[2], 3);
}

// ── 6. Mix of prepend and append ─────────────────────────────────────────────
void test_prepend_and_append_mixed() {
    XORLinkedList l;
    l.append(2);
    l.prepend(1);
    l.append(3);
    l.prepend(0);  // head

    // expected order: 0, 1, 2, 3
    auto v = l.to_vector_forward();
    EXPECT_EQ((int)v.size(), 4);
    EXPECT_EQ(v[0], 0);
    EXPECT_EQ(v[1], 1);
    EXPECT_EQ(v[2], 2);
    EXPECT_EQ(v[3], 3);
}

// ── 7. Remove from head ───────────────────────────────────────────────────────
void test_remove_head() {
    XORLinkedList l;
    l.append(1); l.append(2); l.append(3);

    EXPECT_TRUE(l.remove(1));
    EXPECT_EQ(l.size(), 2);
    EXPECT_FALSE(l.contains(1));

    auto v = l.to_vector_forward();
    EXPECT_EQ(v[0], 2);
    EXPECT_EQ(v[1], 3);

    // backward must also be consistent
    auto bwd = l.to_vector_backward();
    EXPECT_EQ(bwd[0], 3);
    EXPECT_EQ(bwd[1], 2);
}

// ── 8. Remove from tail ───────────────────────────────────────────────────────
void test_remove_tail() {
    XORLinkedList l;
    l.append(1); l.append(2); l.append(3);

    EXPECT_TRUE(l.remove(3));
    EXPECT_EQ(l.size(), 2);
    EXPECT_FALSE(l.contains(3));

    auto v = l.to_vector_forward();
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
}

// ── 9. Remove from middle ─────────────────────────────────────────────────────
void test_remove_middle() {
    XORLinkedList l;
    l.append(1); l.append(2); l.append(3);

    EXPECT_TRUE(l.remove(2));
    EXPECT_EQ(l.size(), 2);

    auto v = l.to_vector_forward();
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 3);

    auto bwd = l.to_vector_backward();
    EXPECT_EQ(bwd[0], 3);
    EXPECT_EQ(bwd[1], 1);
}

// ── 10. Remove non-existent value ─────────────────────────────────────────────
void test_remove_nonexistent() {
    XORLinkedList l;
    l.append(1); l.append(2);

    EXPECT_FALSE(l.remove(99));
    EXPECT_EQ(l.size(), 2);   // list unchanged
}

// ── 11. Remove only element leaves empty list ─────────────────────────────────
void test_remove_only_element() {
    XORLinkedList l;
    l.append(7);

    EXPECT_TRUE(l.remove(7));
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0);
    EXPECT_EQ(l.to_vector_forward().size(), (size_t)0);
}

// ── 12. Duplicate values — only first occurrence removed ──────────────────────
void test_duplicate_values() {
    XORLinkedList l;
    l.append(5); l.append(5); l.append(5);

    EXPECT_TRUE(l.remove(5));          // removes only the first
    EXPECT_EQ(l.size(), 2);
    EXPECT_TRUE(l.contains(5));        // still has copies

    auto v = l.to_vector_forward();
    EXPECT_EQ(v[0], 5);
    EXPECT_EQ(v[1], 5);
}

// ── 13. Size counter stays accurate across mixed operations ───────────────────
void test_size_counter() {
    XORLinkedList l;
    EXPECT_EQ(l.size(), 0);
    l.append(1);   EXPECT_EQ(l.size(), 1);
    l.prepend(0);  EXPECT_EQ(l.size(), 2);
    l.append(2);   EXPECT_EQ(l.size(), 3);
    l.remove(0);   EXPECT_EQ(l.size(), 2);
    l.remove(2);   EXPECT_EQ(l.size(), 1);
    l.remove(1);   EXPECT_EQ(l.size(), 0);
}

// ── 14. XOR identity: forward then backward give exact mirror ─────────────────
void test_xor_identity_symmetry() {
    XORLinkedList l;
    for (int i = 1; i <= 5; ++i) l.append(i);

    auto fwd = l.to_vector_forward();
    auto bwd = l.to_vector_backward();

    // fwd[i] == bwd[n-1-i]  for all i
    int n = (int)fwd.size();
    for (int i = 0; i < n; ++i)
        EXPECT_EQ(fwd[i], bwd[n - 1 - i]);
}

// ── 15. Large list — stress traversal integrity ───────────────────────────────
void test_large_list() {
    XORLinkedList l;
    const int N = 1000;
    for (int i = 0; i < N; ++i) l.append(i);

    EXPECT_EQ(l.size(), N);

    auto v = l.to_vector_forward();
    EXPECT_EQ((int)v.size(), N);
    for (int i = 0; i < N; ++i)
        EXPECT_EQ(v[i], i);
}

// ─────────────────────────────────────────────────────────────────────────────
int main() {
    run_test("empty list",                    test_empty_list);
    run_test("single element",                test_single_element);
    run_test("append + forward traversal",    test_append_forward_traversal);
    run_test("backward traversal",            test_backward_traversal);
    run_test("prepend",                       test_prepend);
    run_test("prepend + append mixed",        test_prepend_and_append_mixed);
    run_test("remove head",                   test_remove_head);
    run_test("remove tail",                   test_remove_tail);
    run_test("remove middle",                 test_remove_middle);
    run_test("remove nonexistent",            test_remove_nonexistent);
    run_test("remove only element",           test_remove_only_element);
    run_test("duplicate values",              test_duplicate_values);
    run_test("size counter",                  test_size_counter);
    run_test("XOR identity symmetry",         test_xor_identity_symmetry);
    run_test("large list stress",             test_large_list);

    std::cout << "\n" << passed << " passed, " << failed << " failed.\n";
    return failed == 0 ? 0 : 1;
}
