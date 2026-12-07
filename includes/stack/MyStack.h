#ifndef MYSTACK_H
#define MYSTACK_H

#include "../node/node.h"
#include "../linked_list_functions/linked_list_functions.h"
#include <iostream>
#include <cassert>
using namespace std;

template <typename T>
class Stack{
public:
    class Iterator{
    public:
        friend class Stack;                     //give access to list to access _ptr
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
        node<T>* _ptr;                          //pointer being encapsulated
    };

    Stack();
    Stack(const Stack<T>& copyMe);
    ~Stack();
    Stack<T>& operator=(const Stack<T>& RHS);   
    T top();
    bool empty();
    void push(T item);
    T pop();
    template<typename TT>
    friend ostream& operator<<(ostream& outs, 
                                        const Stack<TT>& printMe);

    Iterator begin() const;              //Iterator to the head node
    Iterator end() const;                //Iterator to NULL
    int size() const { return _size; }

private:
    node<T>* _top;
    int _size;
};

template <typename T>
Stack<T>::Stack(){
    _top = nullptr;
    _size = 0;
}

template <typename T>
Stack<T>::Stack(const Stack<T>& copyMe){
    _top = _copy_list<T>(copyMe);
    _size = copyMe._size;
}

template <typename T>
Stack<T>::~Stack(){
    _clear_list(_top);
    _size = 0;
}

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack<T>& RHS){
    if (_top == RHS._top)
    {
        return *this;
    }
    _clear_list(_top);
    _top = _copy_list(RHS._top);
    _size = RHS._size;
    return *this;
}

template<typename T>
T Stack<T>::top(){
    assert(_top != nullptr);
    return _top->_item;
}

template<typename T>
bool Stack<T>::empty(){
    return _top == nullptr; 
}

template<typename T>
void Stack<T>::push(T item){
    _insert_head<T>(_top,item);
    _size++;
}
template<typename T>
T Stack<T>::pop(){
    assert(_size > 0);
    _size--;
    return _delete_node<T>(_top,_top);
}

template<typename T>
ostream& operator<<(ostream& outs, 
                                    const Stack<T>& printMe){
    typename Stack<T>::Iterator walker = printMe.begin();
    if (printMe._top == nullptr)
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
template<typename T>
typename Stack<T>::Iterator Stack<T>::begin() const{              //Iterator to the head node
    return _top;
}
template <typename T>
typename Stack<T>::Iterator Stack<T>::end() const{                //Iterator to NULL
    return nullptr;
}

#endif