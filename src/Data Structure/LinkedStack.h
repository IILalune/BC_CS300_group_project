/** @file LinkedStack.h */

#ifndef LINKED_STACK_H_
#define LINKED_STACK_H_

#include "Node.h"
#include "StackInterface.h"

template <class ItemType>
class LinkedStack : public StackInterface<ItemType> {
public:

    LinkedStack();

    ~LinkedStack() override;

    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;

    int getCurrentSize() const override;
    bool isEmpty() const override;
    ItemType peek() const override;
    void push(const ItemType& newItem) override;
    void pop() override;
    void clear() override;

private:
    Node<ItemType>* topPtr;
    int itemCount;
};

// Callers need the template definitions after the class declaration.
#include "LinkedStack.cpp"

#endif
