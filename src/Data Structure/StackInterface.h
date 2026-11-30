/** 
 * @file StackInterface.h
 */

#ifndef STACK_INTERFACE_H_
#define STACK_INTERFACE_H_


template <class ItemType>
class StackInterface {
    public:

        virtual int getCurrentSize() const = 0;

        virtual bool isEmpty() const = 0;

        /**
         * @return The item that was added most recently
         * @throw std::out_of_range If the stack is empty
         */
        virtual ItemType peek() const = 0;

        /**
         * @param newItem item to add
         */
        virtual void push(const ItemType& newItem) = 0;

        /**
         * @throw std::out_of_range If the stack is empty
         */
        virtual void pop() = 0;

        virtual void clear() = 0;

        virtual ~StackInterface() {}
};

#endif
