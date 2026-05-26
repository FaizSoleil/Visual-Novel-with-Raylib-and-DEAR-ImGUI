#ifndef QUEUE_TPP
#define QUEUE_TPP

namespace dsa
{
    template <typename Data>
    Queue<Data>::Queue() {
        first = nullptr;
        last = nullptr;
    };
    template <typename Data>
    Queue<Data>::~Queue() {
        Pointer<Data> pCurrent = first;
        while (pCurrent != nullptr)
        {
            Pointer<Data> nextNode = pCurrent->getNext();
            delete pCurrent;
            pCurrent = nextNode;
        }
    }

    template <typename Data>
    bool Queue<Data>::isEmpty() {
        return (first == nullptr);
    }

    template <typename Data>
    void Queue<Data>::enqueue(Data newData) {
        Pointer<Data> newPtr = new Node<Data>;
        newPtr->setValue(newData);

        if (isEmpty())
        {
            first = newPtr;
            last = newPtr;
        } else
        {
            last->setNext(newPtr);
            newPtr->setPrev(last);
            last = newPtr;
        }
    }

    template <typename Data>
    void Queue<Data>::dequeue() {
        if (isEmpty())
        {
            throw dsa::QueueException("dequeue() called on an empty Queue.");
        } else if (first == last) 
        {
            Pointer<Data> pDelete = first;

            first = nullptr;
            last = nullptr;

            delete pDelete;
        } else
        {
            Pointer<Data> pDelete = first;

            first = first->getNext();
            first->getPrev()->setNext(nullptr);
            first->setPrev(nullptr);

            delete pDelete;
        }
    }

    template <typename Data>
    Data Queue<Data>::peek() {
        if (isEmpty()) throw dsa::QueueException("peek() called on an empty Queue.");

        return first->getValue();
    }

    template <typename Data>
    void Queue<Data>::print() {
        if (isEmpty()) throw dsa::QueueException("print() called on an empty Queue.");

        Pointer<Data> pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->getValue() << " ";
            
            pTraverse = pTraverse->getNext();
        }
        std::cout << std::endl;
    }
}

#endif