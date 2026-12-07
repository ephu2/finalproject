#ifndef VECTOR_CLASS_H
#define VECTOR_CLASS_H

#include <cmath>
#include <iostream>
#include <iomanip>
#include <set>
#include <vector>
#include <list>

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

//array function declaration

template <typename T>
T* allocate(int capacity);
template<typename T>
T* reallocate(T* a, int size, int capacity);            //take array, resize it 
template<typename T>
void print_array(T* a, int size, int capacity = 0, ostream& outs = cout);    //prints 
template <typename T>
void print(T* a, unsigned int how_many, ostream& outs = cout);  //print array
template<typename T>
T* search_entry(T* a, int size, const T& find_me);      //search for 'find me'
template <typename T>
int search(T* a, int size, const T& find_me);           //search for 'find_me' 
template <typename T>
void shift_left(T* a, int& size, int shift_here);       //shift left @ pos:
template <typename T>
void shift_left(T* a, int& size, T* shift_here);        //shift left @ pos: 
template <typename T>
void shift_right(T *a, int &size, int shift_here);      //shift right: 
template <typename T>
void shift_right(T *a, int &size, T* shift_here);       //shift right: 
template<typename T>
void copy_array(T *dest, const T* src, int many_to_copy);      //copy from src to dest
template <typename T>
T* copy_array(const T *src, int size);                  //return a 
template <typename T>
string array_string(const T *a, int size);              //return array 

//add entry declarations

template <typename T>
T* add_entry_template(T* arr,T i,int& size,int& capacity);
template <typename T>
T* insert_entry_template(T* arr,T value,int pos,int& size,int& capacity);
template <typename T>
T* remove_entry_template(T* arr, T value,int& size,int& capacity);
template <typename T>
T* erase_entry_template(T* arr,int pos,int& size,int& capacity);
template <typename T>
T* remove_last_entry_template(T* arr,T item,int& size,int& capacity);

//add entry functions declarations

int* add_entry(int* arr,int i,int& size,int& capacity);
int* insert_entry(int* arr,int value,int pos,int& size,int& capacity);
int* remove_entry(int* arr, int value,int& size,int& capacity);
int* erase_entry(int* arr,int pos,int& size,int& capacity);
int* remove_last_entry(int* arr,int item,int& size,int& capacity);

string* add_entry(string* arr,string i,int& size,int& capacity);
string* insert_entry(string* arr, string value,int pos,int& size,int& capacity);
string* remove_entry(string* arr, string value,int& size,int& capacity);
string* erase_entry(string* arr,int pos,int& size,int& capacity);
string* remove_last_entry(string* arr,string item,int& size,int& capacity);

//array functions template

template <typename T>
void print_array(T* a, int size, int capacity, ostream& outs){
    outs << "(" << setw(2) <<  size << "/"<< capacity << ") [";
    
    for (int i = 0; i < size; i++)
    {
        outs << setw(5) << *(a+i);
    }
    outs << " ]" << endl;
}    

template <typename T>
T* allocate(int capacity) {
    T* p = new T[capacity];
    return p;
}

/**
*@brief get another address for dynamic array
*@param list current array
*@param size size of current array
*@param capacity capacity of new array
*@return pointer to new array
*/
template <typename T>
T* reallocate(T* list, int size, int capacity) {
    T* p = new T[capacity];
    // T* pos=p;
    for (T* q = list; list < q+size; list++, p++)
    {
        *p = *list;
    } 
    p=p-size;
    // pos=g;
    return p;
}

//return pointer to the element
template <typename T>
T* search_entry(T* list, int size, const T& find_me) {
bool found= false;
T* pos = list;
while (found == false && list < pos + size)
{
    if (*list == find_me)
    {
        return list;
    }
    list++;
}
return NULL;
}

template <typename T>
void copy_array(T* dest, const T* src, int many_to_copy) {
    T* pos = dest;
    for (T* q = dest; dest < q + many_to_copy; dest++, src++)
    {
        *dest = *src;
    }
    dest = pos;
}

//returns the position of the element
template <typename T>
int search(T* a, int size, const T& key) {
    T* pos = a;
    for (int i = 0; a < pos + size; i++, a++)
    {
        if (*a == key)
        {
            a = pos;
            return i;
        }
    }
    return -1;
}

/**
*@brief shift the array at the specified index and decrements size
*@param a the array
*@param size size of array
*@param shift_here index to shift at or "remove"
*/
template <typename T>
void shift_left(T* a, int& size, int shift_here) {
    for (T* q = a+shift_here; q < a+size-1; q++)
    {
        *q = *(q+1);
    }
    size--;
}

template <typename T>
void shift_left(T* a, int& size,T* shift_here) {
    for (T* q = shift_here; q < a+size-1; q++)
    {
        *q = *(q+1);
    }
    size--;
}

template <typename T>
void shift_right(T* a, int& size, int shift_here) {
    for (T* q = a+size; q > a+shift_here; q--)
    {
        *q = *(q-1);
    }
    size++;
}

template <typename T>
void shift_right(T* a, int& size, T* shift_here) {
    for (T* q = a+size; q > shift_here; q--)
    {
        *q = *(q-1);
    }
    size++;
}

template <typename T>
T* copy_array(const T* src, int size) {
    T* p = new T[size];
    T* pos = p;
    for (T* q = p; p < q + size; p++, src++)
    {
        *p = *src;
    }
    return pos;
}

template <typename T>
string array_string(const T* a, int size) {
    string s = "[";
    for (int i = 0; i < size; i++)
    {
        s += to_string(*(a+i)) + " ";
    }
    s += "][" + to_string(size) + "]";
    return s;
}

//add entry template

template <typename T>
T* add_entry_template(T* arr,T i,int& size,int& capacity){
    if (size == capacity)
    {
        T* p;
        p = reallocate<T>(arr,size,2*capacity);
        *(p+size)=i;
        size++;
        capacity = 2 * capacity;
        delete[] arr;
        return p;
    }
    else
    {
        *(arr+size)=i;
        size++;
        return arr;
    }
}
template <typename T>
T* insert_entry_template(T* arr,T value,int pos,int& size,int& capacity){
    if (size == capacity)
    {
        T* p;
        p = reallocate<T>(arr,size,2*capacity);
        shift_right<T>(p,size,pos);
        *(p+pos)=value;
        capacity = 2 * capacity;
        delete[] arr;
        return p;
    }
    else
    {
        shift_right<T>(arr,size,pos);
        *(arr+pos)=value;
        return arr;
    }
}
template <typename T>
T* remove_entry_template(T* arr, T value,int& size,int& capacity){
    shift_left<T>(arr,size,search<T>(arr,size,value));
    if (size == capacity/4 && capacity/4 >= MINIMUM_CAPACITY)
    {
        T* p;
        p = reallocate<T>(arr,size,capacity/2);
        capacity = capacity/2;
        delete[] arr;
        return p;
    }
    else
    {
        
        return arr;
    }
}
template <typename T>
T* erase_entry_template(T* arr,int pos,int& size,int& capacity){
    shift_left<T>(arr,size,pos);
    if (size == capacity/4 && capacity/4 >= MINIMUM_CAPACITY)
    {
        T* p;
        p = reallocate<T>(arr,size,capacity/2);
        capacity = capacity/2;
        delete[] arr;
        return p;
    }
    else
    {
        return arr;
    }
}
template <typename T>
T* remove_last_entry_template(T* arr,T item,int& size,int& capacity){
    shift_left<T>(arr,size,size-1);
    if (size == capacity/4 && capacity/4 >= MINIMUM_CAPACITY)
    {
        T* p;
        p = reallocate<T>(arr,size,capacity/2);
        
        capacity = capacity/2;
        delete[] arr;
        return p;
    }
    else
    {
        return arr;
    }
}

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