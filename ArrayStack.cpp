#include <iostream>
#include "ArrayStack.h"
using namespace std;

ArrayStack::ArrayStack() : top(-1) {}

bool ArrayStack::isEmpty() {
    return top == -1;
}

bool ArrayStack::isFull() {
    return top == LIMIT - 1;
}

bool ArrayStack::push(int value) {
    if (isFull()) {
        for (int i = 1; i < LIMIT; ++i) data[i - 1] = data[i];
        data[LIMIT - 1] = value;
        return true;
    }
    data[++top] = value;
    return true;
}

int ArrayStack::pop() {
    if (isEmpty()) return 0;
    return data[top--];
}

int ArrayStack::show_top() {
    return isEmpty() ? 0 : data[top];
}

void ArrayStack::displayStack() {
    if (isEmpty()) {
        cout << "Undo history is empty.\n";
        return;
    }
    cout << "Undo actions (newest first):\n";
    for (int i = top; i >= 0; --i) {
        int action = data[i];
        if (action > 0) cout << "Undo booking of ticket #" << action << "\n";
        else cout << "Undo cancellation of ticket #" << -action << "\n";
    }
}
