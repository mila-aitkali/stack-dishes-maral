#include <iostream>
#include "src/dish.hpp"
#include "src/hello.hpp"
using namespace std;

using DishStack = Stack<Dish>;

int main() {
  DishStack stack;

  Dish one_dish  = Dish("A dish with one fish pattern on it");
  Dish two_dish  = Dish("A dish with two fish patterns on it");
  Dish red_dish  = Dish("A dish with a red fish pattern on it");
  Dish blue_dish = Dish("A dish with a blue fish pattern on it");

  // Size before any pushes – should be 0
  int stack_size = stack.size();
  cout << "Size before pushes: " << stack_size << endl;

  stack.push(one_dish);
  stack.push(two_dish);
  stack.push(red_dish);
  stack.push(blue_dish);

  // Size after four pushes – should be 4
  int size_after_pushes = stack.size();
  cout << "Size after pushes:  " << size_after_pushes << endl;

  // Peek – should be blue fish (no removal)
  Dish peeked_dish = stack.peek();
  cout << "Peek:  " << peeked_dish.get_description() << endl;

  // First pop – should be blue fish
  Dish popped_dish = stack.pop();
  cout << "Pop 1: " << popped_dish.get_description() << endl;

  // Second pop – should be red fish
  Dish another_popped_dish = stack.pop();
  cout << "Pop 2: " << another_popped_dish.get_description() << endl;

  // Final size – should be 2
  int final_size = stack.size();
  cout << "Final size: " << final_size << endl;

  // Overflow test
  cout << "\n--- Overflow test (capacity = 3) ---" << endl;
  Stack<Dish> small_stack(3);
  small_stack.push(one_dish);
  small_stack.push(two_dish);
  small_stack.push(red_dish);
  small_stack.push(blue_dish);  // prints "Stack is full!"

  // Clear test
  cout << "\n--- Clear test ---" << endl;
  cout << "Size before clear: " << small_stack.size() << endl;
  small_stack.clear();
  cout << "Size after clear:  " << small_stack.size() << endl;

  // Generic int stack demo
  cout << "\n--- Generic int stack ---" << endl;
  Stack<int> int_stack(5);
  int_stack.push(10);
  int_stack.push(20);
  int_stack.push(30);
  cout << "Int peek: " << int_stack.peek() << endl;
  cout << "Int pop:  " << int_stack.pop()  << endl;
  cout << "Int size: " << int_stack.size() << endl;

  return 0;
}