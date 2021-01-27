// CMSC 341 - Fall 2020 - Project 1
#include <iomanip>
#include "csr.h"
using namespace std;

CSR::CSR(){
    m_nonzeros = 0;//number of non-zero values
    m_m = 0;//number of rows
    m_n = 0;//number of columns
    m_next = nullptr;//pointer to the next CSR object in linked list
}

CSR::~CSR(){
    delete [] m_values;
    delete [] m_col_index;
    delete [] m_row_index;
}

CSR::CSR(const CSR & rhs){
    m_nonzeros = rhs.m_nonzeros;//number of non-zero values
    m_n = rhs.m_n; //number of columns
    m_m = rhs.m_m; //number of rows

    m_values = new int[m_nonzeros]; //array to store non-zero values
    m_col_index = new int[m_nonzeros]; //array to store column indices
    for(int i = 0; i < m_nonzeros; i++){
        m_values[i] = rhs.m_values[i];
        m_col_index[i] = rhs.m_col_index[i];
    }

    m_row_index = new int[m_m + 1]; //array to store row indices
    for(int i = 0; i < m_m + 1; i++){
        m_row_index[i] = rhs.m_row_index[i];
    }

    m_next = nullptr; //is this right?
}

void CSR::dump(){
    cout << endl;
    if (!empty()){
        for (int i=0;i<m_nonzeros;i++)
            cout << setw(2) << m_values[i] << " ";
        cout << endl;
        for (int i=0;i<m_nonzeros;i++)
            cout << setw(2) << m_col_index[i] << " ";
        cout << endl;
        for (int i=0;i<m_m+1;i++)
            cout << setw(2) << m_row_index[i] << " ";
        cout << endl;
    }
    else
        cout << "The object is empty!";
    cout << endl;
}

void CSR::clear(){
    delete [] m_values;
    delete [] m_col_index;
    delete [] m_row_index;

    m_values = nullptr;//array to store non-zero values
    m_col_index = nullptr;//array to store column indices
    m_row_index = nullptr;//array to store row indices

    m_nonzeros = 0; //number of non-zero values
    m_m = 0; //number of rows
    m_n = 0; //number of columns
}

bool CSR::empty() const{
    if(m_nonzeros == 0)
        return true;
    else
        return false;
}

void CSR::compress(int m, int n, int array[], int arraySize) {
    m_m = m; //number of rows
    m_n = n; //number of columns
    int counter = 0;
    int size = 0;
    for(int i = 0; i < arraySize; i++)
        if(array[i] != 0)
            size++;

    m_values = new int[size]; //TODO: fix this
    m_col_index = new int[size];
    m_row_index = new int[m_m + 1];

    for (int i = 0; i < arraySize; i++) {
        if (counter == 0) {
            m_row_index[counter] = counter;
            counter++;
        }
        if (array[i] != 0) {
            m_values[m_nonzeros] = array[i];

            m_col_index[m_nonzeros] = i % m_n;

            m_nonzeros++;
        }
        if ((i + 1) % (m_n) == 0) {
            m_row_index[counter] = m_nonzeros;
            counter++;
        }
    }
}

int CSR::getAt(int row, int  col) const{
    // check indices here
    if(row > m_m || col > m_n)
        throw range_error("out of range");

    for(int i = m_row_index[row]; i < m_row_index[row+1]; i++){
        if(m_col_index[i] == col){
            return m_values[i];
        }
    }
    return 0;
}

bool CSR::operator==(const CSR & rhs) const{
    for(int i = 0; i < m_nonzeros; i++)
        if(m_values[i] != rhs.m_values[i] || m_col_index[i] != rhs.m_col_index[i])
            return false;
    for(int i = 0; i < m_m + 1; i++)
        if(m_row_index[i] != rhs.m_row_index[i])
            return false;
    if(m_nonzeros != rhs.m_nonzeros || m_m != rhs.m_m || m_n != rhs.m_n)
        return false;
    return true;
}

int CSR::sparseRatio(){
    return m_nonzeros*100/(m_m*m_n);
}