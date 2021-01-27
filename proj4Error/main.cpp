#include <iostream>
#include "car.h"
#include "heap.h"
using namespace std;
// Prototype for 16 bit cyclic hash function; implementation is after
// main().
unsigned cyclic_hash16(string key);

//void heapTestOne() {
//    Heap<int> heapOne;
//    heapOne.insert(3);
//    heapOne.insert(2);
//    heapOne.insert(15);
//
//    cout << "Size is " << heapOne._heap.size() << endl;
//    cout << heapOne.readTop() << " ";
//    heapOne.removeTop();
//    cout << heapOne.readTop() << " ";
//    heapOne.removeTop();
//
//    heapOne.insert(5);
//    heapOne.insert(4);
//    heapOne.insert(45);
//    heapOne.insert(65);
//    heapOne.insert(87);
//
//    cout << endl << "Size is " << heapOne._heap.size() << endl;
//
//
//    cout << heapOne.readTop() << " ";
//    heapOne.removeTop();
//
//    cout << heapOne.readTop() << " ";
//    heapOne.removeTop();
//
//    cout << heapOne.readTop() << " ";
//    heapOne.removeTop();
//
//    cout << heapOne.readTop() << " ";
//    heapOne.removeTop();
//
//
//    int i = 0;
//}

void heapTestTwo() {
    Heap<Car> heapOne;
    Car carOne = Car("x101", 5, "super car");
    Car carTwo = Car("x101", 12, "mega car");
    Car carThree = Car("x101", 4, "shack of cars");
    Car carFour = Car("challenger", 10, "mega car");
    Car carFive = Car("x101", 83, "super car");
    Car carSix = Car("x101", 82, "mega car");
    Car carSeven = Car("x101", 672, "shack of cars");
    Car carEigth = Car("challenger", 827, "mega car");

    heapOne.insert(carOne);
    heapOne.insert(carTwo);
    heapOne.insert(carThree);
    heapOne.insert(carFour);
    heapOne.insert(carFive);
    heapOne.insert(carSix);
    heapOne.insert(carSeven);
    heapOne.insert(carEigth);
}

int main() {

    heapTestTwo();

    return 0;
}

unsigned cyclic_hash16(string key) {
    unsigned usize = 16;
    unsigned s = 5; // shift by 5
    unsigned h = 0;
    for (int i = 0; i < key.length(); i++) {
        h = ((h << s) | (h >> (usize - s)));
        h += key[i];
        h = h & 0xffff;
    }
    return h;
}

unsigned identityHash(int key) {
    return key;
}


// TODO: Why can't I access priority in heap class
// TODO: Try different version of c++
// TODO: Figure out why templated version doesn't work!!!