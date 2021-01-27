// CMSC 341 - Fall 2020 - Project 4
// hash.h

// Templated, hash table implementation.  Each buckets is a heap.  A
// bucket contains objects with the same key values stored as a
// max-heap based on priority.  Collisions are resolved by linear
// probing.

// To work with Heap and HashTable, the template class T must provide
// the following:
//  (a) Default constructor
//  (b) priority function (unsigned priority())
//  (c) key function (string key())
//  (d) overloaded insertion operator

#ifndef _HASH_H
#define _HASH_H

#include <string>
#include "heap.h"

using std::string;

// Hash function typedef.  The hash function must return an 'unsigned
// int' value.  Reduction mod N is the responsiblity of the caller,
// not the hash function.
typedef unsigned (*hash_fn)(string);

class Grader;

template <class T>
class HashTable {

    friend Grader;

public:
    // Constructor.  Requires table size and hash function.
    HashTable(unsigned size, hash_fn hash);

    // Destructor, copy, and assignment
    ~HashTable();
    HashTable(const HashTable<T>& ht);
    const HashTable<T>& operator=(const HashTable<T>& ht);

    // In-line functions

    // Table size; set by constructor
    unsigned tableSize() const { return _N; }
    // Number of entries in the table
    unsigned numEntries() const { return _n; }
    // Load factor
    float lambda() const { return ((float) _n) / _N; }

    // Main hash table functions

    // insert returns 'true' if successful; 'false' otherwise
    bool insert(const T& object);
    // getNext retrieves **and removes** the highest priority order of
    // type indicated by key.  It returns 'true' if successful; 'false'
    // otherwise.
    bool getNext(string key, T& obj);

    // Dump the entire hash table
    void dump() const;

private:
    unsigned _N;       // hash table size
    unsigned _n;       // current number of entries
    hash_fn _hash;     // hash function
    Heap<T> *_table;   // array of heaps

    void tableClear();
};

template<class T>
HashTable<T>::HashTable(unsigned int size, hash_fn hash) : _N(size), _hash(hash) {
    _n = 0;
    _table = new Heap<T>[_N];
}

template<class T>
HashTable<T>::~HashTable() {
    delete[] _table;
}

template<class T>
HashTable<T>::HashTable(const HashTable<T> &ht) {
    _N = ht._N;
    _n = ht._n;
    _hash = ht._hash;
    _table = new Heap<T>[_N];
    for (int i = 0; i < _N; ++i) {
        for (int j = 0; j < ht._table[i]._heap.size(); ++j) {
            _table[i].insert(ht._table[i]._heap[j]);
        }
    }
}

template<class T>
const HashTable<T> &HashTable<T>::operator=(const HashTable<T> &ht) {
    if(&*this != &ht){
        tableClear();
        _N = ht._N;
        _n = ht._n;
        _hash = ht._hash;
        _table = new Heap<T>[_N];
        for (int i = 0; i < _N; ++i) {
            for (int j = 0; j < ht._table[i]._heap.size(); ++j) {
                _table[i].insert(ht._table[i]._heap[j]);
            }
        }
    }
    return *this;
}

template<class T>
bool HashTable<T>::insert(const T &object) {
    int index = _hash(object.key()) % _N;
    _table[index].insert(object);
    _n++;
    if(lambda() > 2){
        cout << "double hash table size" << endl;
        Heap<T> *newTable = new Heap<T>[_N * 2];
        for (int i = 0; i < _N; ++i) {
            for (int j = 0; j < _table[i]._heap.size(); ++j) {
                cout << _table[i]._heap[j] << endl;
                int index = _hash(_table[i]._heap[j].key()) % (_N*2);
                newTable[index].insert(_table[i]._heap[j]);
            }
        }
        int i = 0;
        Heap<T> * tempTable = _table;
        _table = newTable;

        delete [] tempTable;

        _N *= 2;
        int j = 0;
    }
    return true;
}

template<class T>
bool HashTable<T>::getNext(string key, T &obj) {
    // locates bucket using name hashing method as in insert
    // resolves collisions using linear probing
    int index = _hash(key) % _N;

    if(!_table[index]._heap.empty()){
        obj = _table[index].readTop();
        _table[index].removeTop();
        _n--;
        return true;
    }
    return false;
}

template<class T>
void HashTable<T>::dump() const {
    for (int i = 0; i < _N; ++i) {
        cout << "[" << i << "]:" << endl;
        _table[i].dump();
    }
}

template<class T>
void HashTable<T>::tableClear() {
    for (int i = 0; i < _N; ++i) {
        int num = _table[i]._heap.size();
        for (int j = 0; j < num; ++j) {
            _table[i]._heap.pop_back();
        }
    }
    _N = 0;
    _n = 0;
    _hash = nullptr;
    delete [] _table;
    int i = 0;
}

#endif