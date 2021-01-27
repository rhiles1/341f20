#include <iostream>
#include <vector>

using namespace std;

class HashTable;

class Bucket {
public:
    Bucket() {
        key = 0;
        value = "";
    }

    Bucket(int key, const string &value) : key(key), value(value) {}

private:
    friend HashTable;
    int key;
    string value;
};

class HashTable {
public:
    HashTable(int capacity) : capacity(capacity) {
        buckets = new vector<Bucket>[capacity];
    }

    int hash(int key);

    void put(int key, string value);

    string get(int key);

private:
    int size;
    int capacity;
    vector<Bucket> *buckets;
};

void HashTable::put(int key, string value) {
    Bucket bucket(key, value);
    int index = hash(key) % capacity;
    buckets[index].push_back(bucket);

    size++;
//    if (size / capacity > 0.9){
//       vector<Bucket> * honkaJonka = new vector<Bucket>[capacity*2];
//
//    }
}

string HashTable::get(int key) {
    int index = hash(key) % capacity;
    for (int i = 0; i < buckets[index].size(); ++i) {
        if (buckets[index][i].key == key) {
            return buckets[index][i].value;
        }
    }
    throw exception();
}

int HashTable::hash(int key) {
    return (key * 1009 + 1697) % 2147483647; // MAD method -> multiply add (modular) divide
}

int main() {
    HashTable table(50);
    table.put(74, "Jules");
    table.put(42, "The answer to all questions");
    table.put(1034, "I like bananas");
    table.put(24, "Charlie here.  Outta mah bed, J cat!");
    cout << "This should be something about bananas: " << table.get(1034) << endl;
    cout << "Who is in 24? : " << table.get(24) << endl;
    cout << "Who is in 74? : " << table.get(74) << endl;


    return 0;
}