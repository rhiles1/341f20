#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    Queue<int> test1;
    test1.enqueue(2);
    test1.enqueue(3);
    test1.enqueue(4);
    test1.enqueue(5);
    test1.dump();

    cout << "*****" << endl;

    //test1.dequeue();
    //test1.dump();

    cout << "*****" << endl;

    Queue<int> test2;
    test2 = test1;
    //test1.dequeue();

    test2.dump();

    test2 = test1;

    cout << "*****" << endl;

    test2.dump();

    Queue<int> test3(test2);
    test2.dequeue();
    test2.dequeue();
    test2.dequeue();
    test2.dump();
    cout << "*****" << endl;

    test3.dump();


    return 0;
}
