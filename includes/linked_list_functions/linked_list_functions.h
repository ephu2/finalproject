#ifndef LINKED_LIST_FUNCTIONS_H
#define LINKED_LIST_FUNCTIONS_H
#include <cassert>
#include <iostream>

#include "../node/node.h"
using namespace std;

 //Linked List General Functions:
    template <typename T>
    void _print_list(node<T>* head);

    //recursive fun! :)
    // template <typename T>
    // void _print_list_backwards(node<T> *head);

    //return ptr to key or NULL
    template <typename T>
    node<T>* _search_list(node<T>* head,
                                T key);


    template <typename T>
    node<T>* _insert_head(node<T> *&head,
                                T insert_this);

    //insert after ptr
    template <typename T>
    node<T>* _insert_after(node<T>*& head,
                                 node<T> *after_this,
                                 T insert_this);

    //insert before ptr
    template <typename T>
    node<T>* _insert_before(node<T>*& head,
                                  node<T>* before_this,
                                  T insert_this);

    //ptr to previous node
    template <typename T>
    node<T>* _previous_node(node<T>* head,
                                  node<T>* prev_to_this);

    //delete, return item
    template <typename T>
    T _delete_node(node<T>*&head,
                         node<T>* delete_this);

    //duplicate the list...
    template <typename T>
    node<T>* _copy_list(node<T>* head);

    //duplicate list and return the last node of the copy
    template <typename T>
    node<T> *_copy_list(node<T>* &dest, node<T> *src);


    //delete all the nodes
    template <typename T>
    void _clear_list(node<T>*& head);

    //_item at this position
    template <typename T>
    T& _at(node<T>* head, int pos);

        //duplicate list and return the last node of the copy
    template <typename T>
    node<T> *_copy_list(node<T>* &dest, node<T> *src);


    //. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
    //      Sorted List Routines. order: 0: ascending, order: other: descending
    //                              Assume a Sorted List
    //. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .

    template <typename T>
    node<T>* _insert_sorted(node<T>* &head,       //insert
                                  T item,
                                  bool ascending=true);

    //insert or add if a dup
    template <typename T>
    node<T>* _insert_sorted_and_add(node<T>* &head,
                                          T item,
                                          bool ascending=true);
    //node after which this item goes order: 0 ascending
    template <typename T>
    node<T>* _where_this_goes(node<T>* head,
                                   T item,
                                   bool ascending=true);
    //Last Node in the list
    // template <typename T>
    // node<T>* _last_node(node<T>* head);            //never use this function.

    //Function definitions -----------------------------------------------------------------------------
    template <typename T>
    void _print_list(node<T>* head){
        node<T>* walker = head;
        if (head == nullptr)
        {
            cout << "[H]-> |||";
        }
        else{
            while (walker->_next != nullptr)
            {
                cout << "[" << walker->_item << "]-> ";
                walker = walker->_next;
            }
            cout << "[" << walker-> _item << "]-> |||";
        }
        cout << endl;
    }

    //recursive fun! :)
    // template <typename T>
    // void _print_list_backwards(node<T> *head){
    // }

    //return ptr to key or NULL
    template <typename T>
    node<T>* _search_list(node<T>* head,
                                T key){
        node<T>* walker = head;
        while (walker->_next != nullptr)
        {
            if (walker->_item == key)
            {
                return walker;
            }    
            walker = walker->_next;
        }
        if (walker->_item == key)
        {
            return walker;
        }    
        return NULL;
    }

    template <typename T>
    node<T>* _insert_head(node<T> *&head,
                                T insert_this){
        node<T>* p = new node<T>;
        p->_item = insert_this;
        if (head == nullptr)
        {   
            p->_next = nullptr;
        }
        else
        {
            p->_next = head;
        }
        head = p;
        return p;
    }

    //insert after ptr
    template <typename T>
    node<T>* _insert_after(node<T>*& head,
                                 node<T> *after_this,
                                 T insert_this){
        node<T>* walker = head;
        while (walker != after_this && walker->_next != nullptr)
        {
            walker = walker->_next;
        }
        if (walker == after_this)
        {
            node<T>* p = new node<T>;
            p->_item = insert_this;
            p->_next = walker->_next;
            walker->_next = p;
            return p;
        }    
        else
        {
            return NULL;
        }
    }

    //insert before ptr
    template <typename T>
    node<T>* _insert_before(node<T>*& head,
                                  node<T>* before_this,
                                  T insert_this){
        node<T>* walker = head;
        //check if first node is before_this
        if (walker == before_this)
        {
            node<T>* p = new node<T>;
            p->_item = insert_this;
            p->_next = walker;
            head = p;
            return p;
        }
        //loop through
        while (walker->_next != before_this && walker->_next != nullptr)
        {
            walker = walker->_next;
        }
        if (walker->_next == before_this)
        {
            node<T>* p = new node<T>;
            p->_item = insert_this;
            p->_next = walker->_next;
            walker->_next = p;
            return p;
        }    
        else
        {
            return NULL;
        }
    }

    //ptr to previous node
    template <typename T>
    node<T>* _previous_node(node<T>* head,
                                  node<T>* prev_to_this){
        node<T>* walker = head;
        if (head == prev_to_this)
        {
            return nullptr; 
        }
        while (walker->_next != prev_to_this && walker->_next != nullptr)
        {
            walker = walker->_next;
        }
        return walker;
    }

    //delete, return item
    template <typename T>
    T _delete_node(node<T>*&head,
                         node<T>* delete_this){
        node<T>* prev = _previous_node(head,delete_this);
        //check if deleted node is first
        if (prev == nullptr)
        {
            head = delete_this->_next;
        }
        else
        {
            prev->_next = delete_this->_next;
        }
        T item = delete_this->_item;
        delete[] delete_this;
        return item;
    }

    //duplicate the list...
    template <typename T>
    node<T>* _copy_list(node<T>* head){
        if (head == nullptr)
        {
            node<T>* result = nullptr;
            return result;
        }
        else
        {
            node<T>* result = new node<T>;
            node<T>* resultWalker = result;
            node<T>* resultPrev = nullptr;
            node<T>* walker = head;
            //setup
            resultWalker->_item = walker->_item;
            resultWalker->_next = nullptr;
            resultPrev = resultWalker;
            //handling for single node linked list
            if (walker->_next == nullptr)
            {
                return result;
            }
            walker = walker->_next;
            //loop through
            while (walker->_next != nullptr)
            {
                resultWalker = new node<T>;
                resultWalker->_item = walker->_item;
                resultWalker->_next = nullptr;
                resultPrev->_next = resultWalker;
                resultPrev = resultWalker;
                walker = walker->_next;
            }
            //finish last node
            resultWalker = new node<T>;
            resultWalker->_item = walker->_item;
            resultWalker->_next = nullptr;
            resultPrev->_next = resultWalker;
            return result;
        }
    }

    //duplicate list and return the last node of the copy
    template <typename T>
    node<T> *_copy_list(node<T>* &dest, node<T> *src){
        dest = _copy_list(src);
        node<T>* walker = dest;
        if (dest == nullptr)
        {
            return nullptr;
        }
        else
        {
            while (walker->_next != nullptr)
            {
                walker = walker->_next;
            }
        }
        return walker;
    }

    //delete all the nodes
    template <typename T>
    void _clear_list(node<T>*& head){
        //handle empty lists
        if (head == nullptr)
        {
            return;
        }
        //delete in a loop
        node<T>* walkPrev = nullptr;
        while (head->_next != nullptr)
        {
            walkPrev = head;
            head = head->_next;
            delete walkPrev;
        }
        //delete remaining node
        walkPrev = head;
        head = head->_next;
        delete walkPrev;
    }

    //_item at this position
    template <typename T>
    T& _at(node<T>* head, int pos){
        int count = 0;
        node<T>* walker = head;
        while (walker->_next != nullptr && count != pos)
        {
            walker = walker->_next;
            count++;
        }
        if (walker->_next == nullptr)
        {
            assert(walker->_next != nullptr);
        }
        else
        {
            return walker->_item;
        }
    }

    //. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
    //      Sorted List Routines. order: 0: ascending, order: other: descending
    //                              Assume a Sorted List
    //. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .

    template <typename T>
    node<T>* _insert_sorted(node<T>* &head,       //insert
                                  T item,
                                  bool ascending){
            return head;
        }

    //insert or add if a dup
    template <typename T>
    node<T>* _insert_sorted_and_add(node<T>* &head,
                                          T item,
                                          bool ascending){
        return head;                        
        }
    //node after which this item goes order: 0 ascending
    template <typename T>
    node<T>* _where_this_goes(node<T>* head,
                                   T item,
                                   bool ascending){
        return head;
    }
    //Last Node in the list
    // template <typename T>
    // node<T>* _last_node(node<T>* head){
    //     return nullptr;
    // }            //never use this function.

#endif