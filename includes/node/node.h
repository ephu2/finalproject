#ifndef NODE_H
#define NODE_H
#include <iostream>

template <typename T>
struct node
{
public:
    node(const T& item = T(), node* next = nullptr);
    template <typename U>
    friend std::ostream& operator <<(std::ostream& outs,
                                const node<U> &printMe);
    T _item;
    node* _next;
};

template <typename T>
node<T>::node(const T& item, node* next){
    _item = item;
    _next = next;
}

template <typename T>
std::ostream& operator <<(std::ostream& outs,
                                const node<T> &printMe){
outs << printMe._item;
return outs;
}

#endif