#ifndef VECTOR_CLASS_H
#define VECTOR_CLASS_H

#include <cmath>
#include <iostream>
#include <iomanip>
#include <set>
#include <vector>
#include <list>
#include "../array_functions/array_functions.h"

using namespace std;

#define MINIMUM_CAPACITY 3 

template <class T>
class Vector{
public:

    Vector(int capacity = 100);
    Vector(T *arr, int size);
    // big three:
    ~Vector();
    Vector(const Vector<T>& other);
    Vector<T>& operator = (const Vector<T>& rhs);
    //member access functions:
    T& operator [](int index);
    const T& operator [](int index) const;

    T& at(int index);              //return reference to item at position index
    const T& at(int index) const;  //return a const item at position index

    T& front();                         //return item at position 0.
    T& back();                          //return item at the last position


    //Push and Pop functions:
    Vector& operator +=(const T& item); //push_back
    void push_back(const T& item);      //append to the end
    T pop_back();                       //remove last item and return it


    //Insert and Erase:
    void insert(int insert_here, const T& insert_this); //insert at pos
    void erase(int erase_this_index);        //erase item at position
    int index_of(const T& item);             //search for item. retur index.

    //size and capacity:
    void set_size(int size);              //enlarge the vector to this size
    void set_capacity(int capacity);      //allocate this space
    int size() const {return _how_many;}  //return _size
    int capacity() const {return _capacity;} //return _capacity

    bool empty() const;                    //return true if vector is empty

    //OUTPUT:
    template <class U>
    friend ostream& operator <<(ostream& outs, const Vector<U>& _a);
private:
    int _capacity;
    int _how_many;
    T* _vectorPointer;
    T _outOfBounds;
    bool _outOfBoundsBool = false;
}; 

// Member Function Templates
template <class T>
Vector<T>::Vector(int capacity){
    if (capacity < 3)
    {
        capacity = MINIMUM_CAPACITY;
    }
    _vectorPointer = allocate<T>(capacity);
    _capacity = capacity;
    _how_many = capacity;
}

template <class T>
Vector<T>::Vector(T* arr, int size): _capacity(MINIMUM_CAPACITY){
    if (size < 0 )
    {
        size = 0;
    }    
    int addCount = 0;
    _vectorPointer=allocate<T>(_capacity);
    for (int i = 0; i < size; i++)
    {
        _vectorPointer=add_entry_template<T>(_vectorPointer,*(arr+i),addCount,_capacity);
    }
    _how_many = size;
}

//Big three

template <class T>
Vector<T>::~Vector(){
    delete[] _vectorPointer;
}

template <class T>
Vector<T>::Vector(const Vector<T>& other){
    _how_many = other.size();
    _capacity = other.capacity();
    _vectorPointer = copy_array<T>(other._vectorPointer,other.capacity());
}

template <class T>
Vector<T>& Vector<T>::operator=(const Vector<T>& rhs){ 
    if (_vectorPointer == rhs._vectorPointer)
    {
        return *this;
    }
    delete[] _vectorPointer;
    _how_many = rhs.size();
    _capacity = rhs.capacity();
    _vectorPointer = copy_array<T>(rhs._vectorPointer,rhs.capacity());
    return *this;
}

template <class T>
T& Vector<T>::operator [](int index){
    return at(index);
}

template <class T>
const T& Vector<T>::operator [](int index) const{
    return *(_vectorPointer + index);
}

template <class T>
T& Vector<T>::at(int index){
    if (index < _capacity && index >= 0)
    {
        return *(_vectorPointer + index);
    }
    else
    {
        return _outOfBounds;
    }
}

template <class T>
const T& Vector<T>::at(int index) const{
    return *(_vectorPointer+index);
}

template <class T>
T& Vector<T>::front(){
    return at(0);
}

template <class T>
T& Vector<T>::back(){
    return at(_how_many-1);
}

template <class T>
Vector<T>& Vector<T>::operator +=(const T& item){ 
    push_back(item);
    return *(this); 
}

template <class T>
void Vector<T>::push_back(const T& item){
    _vectorPointer = add_entry_template<T>(_vectorPointer,item,_how_many,_capacity);
}

template <class T>
T Vector<T>::pop_back(){
    if (_how_many == 0)
    {
        return -1;
    }
    T val = *(_vectorPointer+_how_many-1); 
    _vectorPointer = remove_last_entry_template<T>(_vectorPointer,0, _how_many, _capacity);
    return val;
}

template <class T>
void Vector<T>::insert(int insert_here, const T& insert_this){
    if (insert_here >= 0 && insert_here <= _how_many)
    {
    _vectorPointer = insert_entry_template<T>(_vectorPointer, insert_this, insert_here, _how_many, _capacity);
    }
}

template <class T>
void Vector<T>::erase(int erase_this_index){
    if (erase_this_index >= 0 && erase_this_index <= _how_many)
    {
        _vectorPointer = erase_entry_template<T>(_vectorPointer,erase_this_index,_how_many, _capacity);
    }    
}

template <class T>
int Vector<T>::index_of(const T& item){
    return search<T>(_vectorPointer, _how_many, item);
}

template <class T>
void Vector<T>::set_size(int size){
    if (size > 0 && size <= _capacity)
    {
        _how_many = size;
    }
}

template <class T>
void Vector<T>::set_capacity(int capacity){
    if (capacity > 0)
    {
        T* p;
        if (capacity >= _how_many)
        {
            p = reallocate(_vectorPointer, _how_many, capacity);
        }
        else if (capacity < _how_many)
        {
            p = reallocate(_vectorPointer, capacity, capacity);
            _how_many = capacity;
        }
        delete[] _vectorPointer;
        _vectorPointer = p;
        _capacity = capacity;        
    }
}

template <class T>
bool Vector<T>::empty() const{
    if (_how_many==0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

template <class U>
ostream& operator <<(ostream& outs, const Vector<U>& _a){
    outs << "(" << setw(2) <<  _a.size() << "/"<< _a.capacity() << ") [";
    for (int i = 0; i < _a.size(); i++)
    {
        outs << setw(5) << *(_a._vectorPointer+i);
    }
    outs << " ]" << endl;
    // if (_a._outOfBoundsBool)
    // {
    //     outs << " out of bounds operation done";
    //     _a._outOfBoundsBool= false;
    // }
    
    return outs;
}

#endif