// CMSC 341 - Fall 2020 - Project 1
#include "csrlist.h"

CSRList::CSRList(){
    m_head = nullptr; //the pointer to the head of the list
    m_size = 0; //the current number of nodes in the list
}

CSRList::CSRList(const CSRList & rhs){
    m_head = nullptr;
    m_size = 0;

    CSR * currNode = m_head;
    CSR * currNodeRHS = rhs.m_head;

    while(currNodeRHS != nullptr){
        CSR * newNode = new CSR();

        newNode->m_nonzeros = currNodeRHS->m_nonzeros;
        newNode->m_n = currNodeRHS->m_n;
        newNode->m_m = currNodeRHS->m_m;

        newNode->m_values = new int[newNode->m_nonzeros]; //array to store non-zero values
        newNode->m_col_index = new int[newNode->m_nonzeros]; //array to store column indices
        for(int i = 0; i < newNode->m_nonzeros; i++){
            newNode->m_values[i] = currNodeRHS->m_values[i];
            newNode->m_col_index[i] = currNodeRHS->m_col_index[i];
        }

        newNode->m_row_index = new int[newNode->m_m + 1]; //array to store row indices
        for(int i = 0; i < newNode->m_m + 1; i++){
            newNode->m_row_index[i] = currNodeRHS->m_row_index[i];
        }

        if(currNode == nullptr){
            m_head = newNode;
            currNode = m_head;
        } // insert at head
        else{
            currNode->m_next = newNode;
            currNode = currNode->m_next;
        }

        m_size++;

        currNodeRHS = currNodeRHS->m_next;
    }

}

CSRList::~CSRList(){
    CSR * currNode = m_head;
    CSR * tempNode = m_head;

    while(tempNode != nullptr){
        tempNode = currNode->m_next;
        delete currNode;
        currNode = tempNode;
    }
    m_head = nullptr;
    m_size = 0;
}

bool CSRList::empty() const{
    if(m_size == 0)
        return true;
    else
        return false;
}

void CSRList::insertAtHead(const CSR & matrix){
    CSR * newNode = new CSR();

    newNode->m_nonzeros = matrix.m_nonzeros;
    newNode->m_n = matrix.m_n;
    newNode->m_m = matrix.m_m;

    newNode->m_values = new int[newNode->m_nonzeros]; //array to store non-zero values
    newNode->m_col_index = new int[newNode->m_nonzeros]; //array to store column indices
    for(int i = 0; i < newNode->m_nonzeros; i++){
        newNode->m_values[i] = matrix.m_values[i];
        newNode->m_col_index[i] = matrix.m_col_index[i];
    }

    newNode->m_row_index = new int[newNode->m_m + 1]; //array to store row indices
    for(int i = 0; i < newNode->m_m + 1; i++){
        newNode->m_row_index[i] = matrix.m_row_index[i];
    }

    CSR * tempNode = m_head;
    m_head = newNode;
    newNode->m_next = tempNode;

    m_size++;
}

void CSRList::clear(){
    CSR * currNode = m_head;
    CSR * afterCurrNode = m_head;
    while(currNode != nullptr){
        afterCurrNode = currNode->m_next;
        delete currNode;
        currNode = afterCurrNode;
    }
    m_head = nullptr;
    m_size = 0;
}

int CSRList::getAt(int CSRIndex, int row, int col) const{ //TODO
    if(CSRIndex > m_size - 1)
        throw range_error("out of range");
    CSR * currNode = m_head;
    for(int i = 0; i < CSRIndex; i++){
        currNode = currNode->m_next;
    }
    return currNode->getAt(row, col);
}

void CSRList::dump(){
    if (!empty()){
        CSR * temp = m_head;
        while (temp != nullptr){
            temp->dump();
            temp = temp->m_next;
        }
    }
    else
        cout << "Error: List is empty!" << endl;
}

bool CSRList::operator== (const CSRList & rhs) const{
    CSR * currNode = m_head;
    CSR * currNodeRHS = rhs.m_head;
    while(currNode != nullptr){
        for(int i = 0; i < currNode->m_nonzeros; i++)
            if(currNode->m_values[i] != currNodeRHS->m_values[i] || currNode->m_col_index[i] != currNodeRHS->m_col_index[i])
                return false;
        for(int i = 0; i < currNode->m_m + 1; i++)
            if(currNode->m_row_index[i] != currNodeRHS->m_row_index[i])
                return false;
        if(currNode->m_nonzeros != currNodeRHS->m_nonzeros || currNode->m_m != currNodeRHS->m_m || currNode->m_n != currNodeRHS->m_n)
            return false;
        currNode = currNode->m_next;
        currNodeRHS = currNodeRHS->m_next;
    }
    return true;
}

const CSRList& CSRList::operator=(const CSRList & rhs){
    cout << "assignment!" << endl;
    if(this != &rhs){
        this->clear();

        m_head = nullptr;
        m_size = 0;

        CSR * currNode = m_head;
        CSR * currNodeRHS = rhs.m_head;

        while(currNodeRHS != nullptr){
            CSR * newNode = new CSR();

            newNode->m_nonzeros = currNodeRHS->m_nonzeros;
            newNode->m_n = currNodeRHS->m_n;
            newNode->m_m = currNodeRHS->m_m;

            newNode->m_values = new int[newNode->m_nonzeros]; //array to store non-zero values
            newNode->m_col_index = new int[newNode->m_nonzeros]; //array to store column indices
            for(int i = 0; i < newNode->m_nonzeros; i++){
                newNode->m_values[i] = currNodeRHS->m_values[i];
                newNode->m_col_index[i] = currNodeRHS->m_col_index[i];
            }

            newNode->m_row_index = new int[newNode->m_m + 1]; //array to store row indices
            for(int i = 0; i < newNode->m_m + 1; i++){
                newNode->m_row_index[i] = currNodeRHS->m_row_index[i];
            }

            if(currNode == nullptr){
                m_head = newNode;
                currNode = m_head;
            } // insert at head
            else{
                currNode->m_next = newNode;
                currNode = currNode->m_next;
            }

            m_size++;

            currNodeRHS = currNodeRHS->m_next;
        }
    }
    return *this;
}

int CSRList::averageSparseRatio(){
    int average = 0;
    int counter = 0;
    CSR * currNode = m_head;
    while(currNode != nullptr){
        average += currNode->sparseRatio();
        counter ++;
        currNode = currNode->m_next;
    }
    return average/counter;
}