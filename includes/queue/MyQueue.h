#ifndef MYQUEUE_H
#define MYQUEUE_H

#include "../node/node.h"
#include "../linked_list_functions/linked_list_functions.h"
#include <iostream>
using namespace std;

template <typename T>
class Queue
{
public:
    class Iterator{
    public:
        friend class Queue;          //give access to list to access _ptr
        Iterator(){                                     //default ctor
            _ptr = nullptr;
        }
        Iterator(node<T>* p){                  //Point Iterator to where p is pointing to
            _ptr = p;
        }
        operator bool(){                                //casting operator: true if _ptr not NULL
            if (_ptr == nullptr)
            {
                return false;
            }
            else
            {
                return true;
            }
        }                                                //      this turned out to be a pain!

        T& operator *(){                        //dereference operator
            return _ptr->_item;
        }
        node<T>* operator ->(){                       //member access operator
            return _ptr;
        }
        bool is_null(){                                 //true if _ptr is NULL
            if (_ptr == nullptr)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        friend bool operator !=(const Iterator& left,
                                const Iterator& right){ //true if left != right
            if (left._ptr == right._ptr)
            {
                return false;
            }
            else
            {
                return true;
            }
        }

        friend bool operator ==(const Iterator& left,
                                const Iterator& right){ //true if left == right
            if (left._ptr == right._ptr)
            {
                return true;
            }
            else
            {
                return false;
            }
        } 

        Iterator& operator++(){                         //member operator: ++it; or ++it = new_value
            _ptr = _ptr->_next; 
            return _ptr;
        }
        friend Iterator operator++(Iterator& it,
                                   int unused){         //friend operator: it++
            node<T>* prev = it._ptr;
            it._ptr = it._ptr->_next;
            return Iterator(prev);
        }
    private:
        node<T>* _ptr;               //pointer being encapsulated
    };

    Queue();

    Queue(const Queue<T>& copyMe);
    ~Queue();
    Queue& operator=(const Queue<T>& RHS);

    bool empty();
    T front();
    T back();

    void push(T item);
    T pop();

    Iterator begin() const;            //Iterator to the head node
    Iterator end() const;              //Iterator to NULL
    void print_pointers();
    int size() const { return _size; }
    template<typename TT>
    friend ostream& operator << (ostream& outs, const Queue<TT>& printMe);
private:
    node<T>* _front;
    node<T>* _rear;
    int _size;
};

template <typename T>
Queue<T>::Queue(){
    _front = nullptr;
    _rear = nullptr;
    _size = 0;
}

template <typename T>
Queue<T>::Queue(const Queue<T>& copyMe){
    node<T>* p = copyMe._front;
    _front = _copy_list(p);
    _size = copyMe._size;
    node<T>* walker = _front;
    while (walker->_next != nullptr)
    {
        walker = walker->_next;    //move to next node
    }
    _rear=walker;
}

template <typename T>
Queue<T>::~Queue(){
    _clear_list(_front);
    _size = 0;
}

template <typename T>
Queue<T>& Queue<T>::operator=(const Queue<T>& RHS){
    if (_front == RHS._front)
    {
        return *this;
    }
    _clear_list(_front);
    _front = _copy_list(RHS._front);
    _size = RHS._size;
    _rear = RHS._rear;
    return *this;
}

template <typename T>
bool Queue<T>::empty(){
    return _front == nullptr;
}

template <typename T>
T Queue<T>::front(){
    return _front->_item;
}

template <typename T>
T Queue<T>::back(){
    return _rear->_item;
}

template <typename T>
void Queue<T>::push(T item){
    node<T>* p = new node<T>;
    p->_item = item;
    p->_next = nullptr;
    if (_rear != nullptr)
    {
        _rear->_next = p;
    }
    else
    {
        _front = p;
    }
    _rear = p;
    _size++;
}
template <typename T>
T Queue<T>::pop(){
    assert(_front != nullptr);
    node<T>* newFront = nullptr;
    T item;
    if (_front->_next != nullptr)
    {
        newFront  = _front->_next;  
        item = _delete_node(_front,_front); 
        _front = newFront;
    }
    else
    {
        item = _delete_node(_front,_front);
        _front = nullptr;
        _rear = nullptr;
    }
    _size--;
    return item;
}

template <typename T>
typename Queue<T>::Iterator Queue<T>::begin() const {            //Iterator to the head node
    return _front;
}

template <typename T>
typename Queue<T>::Iterator Queue<T>::end() const{              //Iterator to NULL
    return nullptr;
}

template <typename T>
void Queue<T>::print_pointers(){
    cout << _front << endl;
    cout << _rear << endl;
}

template<typename TT>
ostream& operator << (ostream& outs, const Queue<TT>& printMe){
    typename Queue<TT>::Iterator walker = printMe._front;
    if (printMe._front == nullptr)
    {
        outs << "[H]-> |||";
    }
    else{
        while (walker->_next != nullptr)
        {
            outs << "[" << walker->_item << "]-> ";
            walker = walker->_next;
        }
        outs << "[" << walker-> _item << "]-> |||";
    }
    outs << endl;
    return outs;
}

#endif