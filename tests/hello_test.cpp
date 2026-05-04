#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include <iostream>
#include <cassert>
#include "../src/dish.hpp"
#include "../src/hello.hpp"
using namespace std;

using DishStack = Stack<Dish>;

// ── helpers ──────────────────────────────────────────────────────────────────
int passed = 0;
int failed = 0;

void report(const string& name, bool condition) {
  if (condition) {
    cout << "  [PASS] " << name << endl;
    ++passed;
  } else {
    cout << "  [FAIL] " << name << endl;
    ++failed;
  }
}

// ── tests ────────────────────────────────────────────────────────────────────
void test_initial_size() {
  DishStack s;
  report("Initial size is 0", s.size() == 0);
}

void test_push_and_size() {
  DishStack s;
  s.push(Dish("dish one"));
  s.push(Dish("dish two"));
  report("Size is 2 after two pushes", s.size() == 2);
}

void test_pop_returns_lifo_order() {
  DishStack s;
  s.push(Dish("first"));
  s.push(Dish("second"));
  Dish top = s.pop();
  report("Pop returns last-pushed item", top.get_description() == "second");
  report("Size decreases after pop",    s.size() == 1);
}

void test_peek_does_not_remove() {
  DishStack s;
  s.push(Dish("only dish"));
  Dish p = s.peek();
  report("Peek returns top item",       p.get_description() == "only dish");
  report("Peek does not change size",   s.size() == 1);
}

void test_push_when_full() {
  Stack<Dish> s(2);
  s.push(Dish("a"));
  s.push(Dish("b"));
  cout << "  [INFO] Expecting 'Stack is full!' message below:" << endl;
  s.push(Dish("c"));          // should print warning
  report("Size unchanged after overflow push", s.size() == 2);
}

void test_clear() {
  DishStack s;
  s.push(Dish("x"));
  s.push(Dish("y"));
  s.clear();
  report("Size is 0 after clear", s.size() == 0);
}

void test_generic_int_stack() {
  Stack<int> s(5);
  s.push(100);
  s.push(200);
  report("Int stack peek is 200", s.peek() == 200);
  report("Int stack pop  is 200", s.pop()  == 200);
  report("Int stack size is 1",   s.size() == 1);
}

// ── main ─────────────────────────────────────────────────────────────────────
int main() {
  cout << "Running Stack tests...\n" << endl;

  test_initial_size();
  test_push_and_size();
  test_pop_returns_lifo_order();
  test_peek_does_not_remove();
  test_push_when_full();
  test_clear();
  test_generic_int_stack();

  cout << "\nResults: " << passed << " passed, " << failed << " failed." << endl;
  return failed == 0 ? 0 : 1;
}