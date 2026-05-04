#pragma once
#include <iostream>
#include <new>
#include <stdexcept>
using namespace std;

// Generic Stack backed by a raw buffer.
// No default constructor required on T.
template <typename T>
class Stack {
  private:
    unsigned char* raw; // raw buffer – no default constructor needed for T
    int capacity;
    int top_index;      // -1 when empty

    T* slot(int i) { return reinterpret_cast<T*>(raw + i * sizeof(T)); }

  public:
    // Constructor – default capacity of 10
    Stack(int capacity = 10) {
      this->capacity  = capacity;
      this->top_index = -1;
      this->raw       = new unsigned char[capacity * sizeof(T)];
    }

    // Destructor – destroy live elements and free the buffer
    ~Stack() {
      for (int i = 0; i <= top_index; ++i) slot(i)->~T();
      delete[] raw;
    }

    // Adds an element on top of the stack.
    // Prints an error message if the stack is full.
    void push(T item) {
      if (top_index == capacity - 1) {
        cout << "Stack is full! Could not push item." << endl;
        return;
      }
      new (slot(++top_index)) T(item);
    }

    // Removes and returns the top element.
    // Throws if the stack is empty.
    T pop() {
      if (top_index == -1) throw runtime_error("Stack is empty! Cannot pop.");
      T item = *slot(top_index);
      slot(top_index--)->~T();
      return item;
    }

    // Returns the top element without removing it.
    // Throws if the stack is empty.
    T peek() {
      if (top_index == -1) throw runtime_error("Stack is empty! Cannot peek.");
      return *slot(top_index);
    }

    // Returns the number of elements currently in the stack.
    int size() {
      return top_index + 1;
    }

    // Removes all elements from the stack.
    void clear() {
      for (int i = 0; i <= top_index; ++i) slot(i)->~T();
      top_index = -1;
    }
};