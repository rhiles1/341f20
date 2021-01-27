// CMSC 341 - Fall 2020 - Project 3
// PQueue: an ER triage queue using a skew heap and function pointers

#include "pqueue.h"
using namespace std;
using std::cout;
using std::endl;
using std::domain_error;

PQueue::PQueue(prifn_t priFn) {
    priority = priFn;
    _size = 0;
    _heap = nullptr;
}

PQueue::~PQueue() {
    clear(_heap);
    _heap = nullptr;
    _size = 0;
}

PQueue::PQueue(const PQueue& rhs) {
    cout << "HIYA !!!!!!" << endl;
    _heap = nullptr;
    priority = rhs.priority;
    postOrderCopy(rhs._heap); // TODO: figure out insertion order
}

PQueue& PQueue::operator=(const PQueue& rhs) {
    // first, free the host
    if(this != &rhs){
        clear(_heap);
        _heap = nullptr;
        _size = 0;
        priority = rhs.priority;
        postOrderCopy(rhs._heap); // TODO: figure out insertion order
    }
    return *this;
}

void PQueue::insertPatient(const Patient& input) { // i should really be able to merge with nodes directly
    Node * newPatient = new Node(input);
    _heap = mergeHelp(_heap, newPatient);
    _size++;
}

void PQueue::bumpRoot() {
    Node * tempNode = _heap;

    _heap = _heap->_left;
    _heap = mergeHelp(_heap, tempNode->_right);
    _size--;
}

Patient PQueue::getNextPatient() {
    Node * oldRoot = _heap;
    Patient tempPatient = _heap->_patient;
    bumpRoot();

    delete oldRoot;

    return tempPatient;
}

void PQueue::mergeWithQueue(PQueue& rhs) { // something fishy here
    int j = 0;
    _heap = mergeHelp(_heap, rhs._heap);
    _size += rhs._size;
    rhs._heap = nullptr;
    rhs._size = 0;
    int i = 0;
}

Node * PQueue::mergeHelp(Node * h1, Node * h2){
    // If one of the heaps is empty
    if (h1 == nullptr){
        return h2;
    }
    if (h2 == nullptr){
        return h1;
    }

    // Make sure that h1 has smaller
    // key.
    if (priority(h1->_patient) >= priority(h2->_patient)){
        swap(h1, h2);
    }

    // Swap h1->left and h1->right
    swap(h1->_left, h1->_right);

    // Merge h2 and h1->left and make
    // merged tree as left of h1.
    h1->_left = mergeHelp(h2, h1->_left);

    return h1;
}

void PQueue::clear(Node * aNode) {
    if(aNode == nullptr){
        return;
    }

    clear(aNode->_left);

    clear(aNode->_right);

    delete aNode;
}

int PQueue::numPatients() const {
    return _size;
}

void PQueue::printPatientQueue() const {
    printPreorder(_heap);
}

prifn_t PQueue::getPriorityFn() const {
    return priority;
}

void PQueue::setPriorityFn(prifn_t priFn) {
    priority = priFn;
    // rebuild
    PQueue newQueue = PQueue(priFn); // memory leak
    while(_heap != nullptr){
        Node * tempNode = _heap;
        bumpRoot();
        newQueue.insertPatient(tempNode->_patient);
        delete tempNode;
    }
    mergeWithQueue(newQueue);

    int i = 0;

}

void PQueue::dump() const
{
    printInorder(_heap);
}

void PQueue::printInorder(Node * aNode) const
{
    if(aNode == nullptr){
        return;
    }
    cout << "(";
    printInorder(aNode->_left);

    cout << aNode->_patient.getTriage() << ":";
    cout << aNode->_patient.getPatient();

    printInorder(aNode->_right);

    cout << ")";
}

void PQueue::printPreorder(Node * aNode) const
{
    if(aNode == nullptr){
        return;
    }

    cout << "[" << aNode->_patient.getTriage() << "]" << " Patient: " << aNode->_patient.getPatient() << ", triage: " << aNode->_patient.getTriage() << ", temperature: " <<
    aNode->_patient.getTemperature() << ", oxygen: " << aNode->_patient.getOxygen() << ", RR: " << aNode->_patient.getRR() <<
    ", HR: " << aNode->_patient.getHR() << ", BP: " << aNode->_patient.getBP() << endl;

    printPreorder(aNode->_left);
    printPreorder(aNode->_right);
}

ostream& operator<<(ostream& sout, const Patient& patient) {
    sout << "Patient: " << patient.getPatient() << ", triage: " << patient.getTriage()
         << ", temperature: " << patient.getTemperature() << ", oxygen: " << patient.getOxygen() << ", RR: "
         << patient.getRR() << ", HR: " << patient.getHR() << ", BP: " << patient.getBP();
    return sout;
}

ostream& operator<<(ostream& sout, const Node& node) {
    sout << node.getPatient();
    return sout;
}


// plan of attack
// implement copy constructor and overloaded assignment operator

void PQueue::postOrderCopy(Node * aNode){
    if(aNode == nullptr){
        return;
    }
    postOrderCopy(aNode->_left);
    postOrderCopy(aNode->_right);
    insertPatient(aNode->_patient);

}

