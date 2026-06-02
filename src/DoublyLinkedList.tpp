#ifdef __INTELLISENSE__
#include "../include/DoublyLinkedList.hpp"
#endif //This here so the real-time error checker stops putting red squiggles error here.
namespace dsa
{
    template <typename Data>
    void DoublyLinkedList<Data>::setFirst(PtrDoublyNode<Data> newPtr) {
        first_ = newPtr;
    };

    template <typename Data>
    PtrDoublyNode<Data> DoublyLinkedList<Data>::getFirst() const {
        return first_;
    };

    template <typename Data>
    PtrDoublyNode<Data> DoublyLinkedList<Data>::getLast() const {
        return last_;
    };

    template <typename Data>
    void DoublyLinkedList<Data>::setLast(PtrDoublyNode<Data> newPtr) {
        last_ = newPtr;
    };

    template <typename Data>
    DoublyLinkedList<Data>::DoublyLinkedList() {
        first_ = nullptr;
        last_ = nullptr;
    };
    template <typename Data>
    DoublyLinkedList<Data>::~DoublyLinkedList() {
        dsa::PtrDoublyNode<Data> pCurrent = first_;
        while (pCurrent != nullptr)
        {
            dsa::PtrDoublyNode<Data> nextNode = pCurrent->getNext();
            delete pCurrent;
            pCurrent = nextNode;
        }
    }

    template <typename Data>
    DoublyLinkedList<Data>::DoublyLinkedList(const DoublyLinkedList& other) {
        first_ = nullptr;
        last_ = nullptr;

        PtrDoublyNode<Data> currentTemp = other.first_;

        while(currentTemp != nullptr)
        {
            insertLast(currentTemp->getValue());
            currentTemp = currentTemp->getNext();
        }
    }

    template<typename Data>
    DoublyLinkedList<Data>& DoublyLinkedList<Data>::operator=(const DoublyLinkedList& other)
    {
        if (this == &other) return *this; //self assignment check

        while (!isEmpty()) //empty current DoublyLinkedList
            deleteFirst();

        auto current = other.first_;

        while (current != nullptr)
        {
            insertLast(current->getValue());
            current = current->getNext();
        }

        return *this; // this is a pointer to the current object, which is the one being assigned.
    }

    template <typename Data>
    bool DoublyLinkedList<Data>::isEmpty() const {
        return (first_ == nullptr);
    }

    template <typename Data>
    void DoublyLinkedList<Data>::insertFirst(Data& newData) {
        PtrDoublyNode<Data> newPtr = new DoublyNode<Data>;
        newPtr->setValue(newData);

        if (isEmpty())
        {
            first_ = newPtr;
            last_ = newPtr;
        } else
        {
            newPtr->setNext(first_);
            first_->setPrev(newPtr);
            first_ = newPtr;
        }
    }

    template <typename Data>
    void DoublyLinkedList<Data>::insertLast(Data& newData) {
        dsa::PtrDoublyNode<Data> newPtr = new DoublyNode<Data>;
        newPtr->setValue(newData);

        if (isEmpty())
        {
            first_ = newPtr;
            last_ = newPtr;
        } else
        {
            last_->setNext(newPtr);
            newPtr->setPrev(last_);
            last_ = newPtr;
        }
    }

    template <typename Data>
    void DoublyLinkedList<Data>::deleteFirst() {
        if (isEmpty())
        {
            throw dsa::DoublyLinkedListException("deleteFirst() called on an empty DoublyLinkedList.");
        } else if (first_ == last_) 
        {
            dsa::PtrDoublyNode<Data> pDelete = first_;

            first_ = nullptr;
            last_ = nullptr;

            delete pDelete;
        } else
        {
            dsa::PtrDoublyNode<Data> pDelete = first_;

            first_ = first_->getNext();
            first_->getPrev()->setNext(nullptr);
            first_->setPrev(nullptr);

            delete pDelete;
        }
    }

    template <typename Data>
    Data DoublyLinkedList<Data>::peek() const {
        if (isEmpty()) throw dsa::DoublyLinkedListException("peek() called on an empty DoublyLinkedList.");

        return first_->getValue();
    }

    template <typename Data>
    void DoublyLinkedList<Data>::print() const {
        if (isEmpty()) throw dsa::DoublyLinkedListException("print() called on an empty DoublyLinkedList.");

        dsa::PtrDoublyNode<Data> pTraverse = first_;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->getValue() << " ";
            
            pTraverse = pTraverse->getNext();
        }
        std::cout << std::endl;
    }
}