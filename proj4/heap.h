// CMSC 341 - Fall 2020 - Project 4
// heap.h
// Templated, vector-based heap implementation

// To work with Heap, the template class T must provide the following:
//  (a) Default constructor
//  (b) priority function (unsigned priority())
//  (c) overloaded insertion operator
// To work with Heap *and* HashTable, it also needs:
//  (d) key function (string key())

#ifndef _HEAP_H
#define _HEAP_H

#include <iostream>
#include <vector>
#include <exception>
#include <utility>   // swap

using std::vector;
using std::endl;
using std::cout;
using std::swap;
using std::range_error;

// To work with Heap and HashTable, class T must provide the
// following:
//  (a) Default constructor
//  (b) priority function (unsigned priority())
//  (c) key function (string key())
//  (d) overloaded insertion operator

class Grader;

template <class T>
class Heap {

    friend Grader;
public:
    // Constructor
    Heap();
    // Inline functions: size, empty, used
    unsigned size() const { return _heap.size() - 1 ; }
    bool empty() const { return _heap.size() <= 1 ; }
    bool used() const { return _used ; }

    // Main heap operations: insert, read, remove
    void insert(const T &object);
    T readTop() const;
    void removeTop();

    // Dump the entire heap
    void dump() const;

    // Root node always has index 1
    static const unsigned ROOT = 1;

    vector<T> _heap;
private:
    // Vector-based heap
    bool _used;        // Has the heap ever been used?  Needed for
    // linear probing.

    // *********************************************
    // Private helper function declarations go here!
    // *********************************************
    int PARENT(int i)
    {
        return (i - 1) / 2;
    }

    int LEFT(int i)
    {
        return (2 * i + 1);
    }

    // return right child of A[i]
    int RIGHT(int i)
    {
        return (2 * i + 2);
    }

    void heapify_up(int index);

    void heapify_down(int i);

    void heapClear();
};

template<class T>
Heap<T>::Heap() {
    _used = false;
}

template<class T>
void Heap<T>::insert(const T &object) {
    _heap.push_back(object);
    int index = size();
    heapify_up(index);
}

template<class T>
T Heap<T>::readTop() const {
    if(_heap.empty())
        throw range_error("Heap is empty!!!");
    return _heap[0];
}

template<class T>
void Heap<T>::removeTop() {
    try {
        // if heap has no elements, throw an exception
        if (_heap.size() == 0)
            throw range_error("Vector<X>::at() : "
                              "index is out of range(Heap underflow)");

        // replace the root of the heap with the last element
        // of the vector
        if(_heap.size() == 1) {
            _heap.pop_back();
        }
        else{
            for (int i = 0; i < _heap.size() - 1; ++i) {
                _heap.at(i) = _heap.at(i + 1);
            }
            _heap.pop_back();
        }

        // call heapify-down on root node
        if(_heap.size() != 0)
            heapify_down(0);
    }
        // catch and print the exception
    catch (const range_error(& oor)) {
        cout << "\n" << oor.what();
    }
}

template<class T>
void Heap<T>::dump() const {
    for (int i = 0; i < _heap.size(); ++i) {
        cout << _heap.at(i) << endl;
    }
}

template<class T>
void Heap<T>::heapify_up(int index) {
    if (_heap[PARENT(index)].priority() < _heap[index].priority())
    {
        // swap the two if heap property is violated
        swap(_heap[index], _heap[PARENT(index)]);

        // call Heapify-up on the parent
        heapify_up(PARENT(index));
    }
}

template<class T>
void Heap<T>::heapify_down(int i) {
    // get left and right child of node at index i
    int left = LEFT(i);
    int right = RIGHT(i);

    int largest = i;

    // compare A[i] with its left and right child
    // and find largest value
    if (left < size() && _heap[left].priority() > _heap[i].priority())
        largest = left;

    if (right < size() && _heap[right].priority() > _heap[largest].priority())
        largest = right;

    // swap with child having greater value and
    // call heapify-down on the child
    if (largest != i) {
        swap(_heap[i], _heap[largest]);
        heapify_down(largest);
    }
}

template<class T>
void Heap<T>::heapClear() {
    int num = _heap.size();
    for (int j = 0; j < num; ++j) {
        _heap.pop_back();
    }
}

#endif