#ifndef ARRAY_FUNCTIONS_H
#define ARRAY_FUNCTIONS_H

#define MINIMUM_CAPACITY 3 

#include <string>

using namespace std;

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

#endif