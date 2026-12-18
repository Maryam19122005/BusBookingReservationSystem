#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

class ArrayStack {
    static const int LIMIT = 5;
    int data[LIMIT];
    int top;
public:
    ArrayStack();
    bool isEmpty();
    bool isFull();
    bool push(int value);
    int pop();
    int show_top();
    void displayStack();
};

#endif
