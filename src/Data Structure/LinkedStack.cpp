/** @file LinkedStack.cpp */

#ifndef LINKED_STACK_CPP_
#define LINKED_STACK_CPP_

#include "LinkedStack.h"
#include <stdexcept>

template <class ItemType>
LinkedStack<ItemType>::LinkedStack() {
    topPtr = nullptr;
    itemCount = 0;
}

template <class ItemType>
LinkedStack<ItemType>::~LinkedStack() {
    clear();
}

template <class ItemType>
int LinkedStack<ItemType>::getCurrentSize() const {
    return itemCount;
}

template <class ItemType>
bool LinkedStack<ItemType>::isEmpty() const {
    return itemCount == 0;
}

template <class ItemType>
ItemType LinkedStack<ItemType>::peek() const {
    if (isEmpty()) {
        throw std::out_of_range("LinkedStack::peek(): the stack is empty");
    }

    return topPtr->getItem();
}

template <class ItemType>
void LinkedStack<ItemType>::push(const ItemType& newItem) {
    topPtr = new Node<ItemType>(newItem, topPtr);
    itemCount++;
}

template <class ItemType>
void LinkedStack<ItemType>::pop() {
    if (isEmpty()) {
        throw std::out_of_range("LinkedStack::pop(): the stack is empty");
    }

    Node<ItemType>* oldTop = topPtr;
    topPtr = topPtr->getNext();
    delete oldTop;  // Also releases the item the node held.
    itemCount--;
}

template <class ItemType>
void LinkedStack<ItemType>::clear() {
    while (!isEmpty()) {
        pop();
    }
}

#endif
