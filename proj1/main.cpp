// CMSC 341 - Fall 2020 - Project 1

#include "csr.cpp"
#include "csrlist.cpp"

bool testEquality(CSR& a, CSR& b);
bool testEquality(CSRList& a, CSRList& b);

int main()
{
    try{
        CSR aCSR;
        int array1[] = {10,20,0,0,0,0,0,30,0,40,0,0,0,0,50,60,70,0,0,0,0,0,0,80};
        aCSR.compress(4,6,array1,24);//initialize object aCSR
        CSR bCSR(aCSR);//create bCSR using copy constructor
        CSR cCSR;
        int array2[] = {0,0,0,0,100,200,0,0,300};
        cCSR.compress(3,3,array2,9);//initialize object cCSR
        CSR dCSR(cCSR);//create dCSR using copy constructor

        CSRList aCSRList;//create aCSRList
        aCSRList.insertAtHead(aCSR);
        aCSRList.insertAtHead(cCSR);
        CSRList bCSRList;//create bCSRList
        bCSRList.insertAtHead(dCSR);
        bCSRList.insertAtHead(bCSR);

        cout << endl << "Dumping aCSRList:" << endl;
        aCSRList.dump();
        cout << endl << "Dumping bCSRList:" << endl;
        bCSRList.dump();

        if (testEquality(cCSR,dCSR)) cout << endl << "testEquality(cCSR,dCSR) passed!" << endl;
        else cout << endl << "testEquality(cCSR,dCSR) failed!" << endl;
        if (testEquality(aCSR,dCSR)) cout << endl << "testEquality(aCSR,dCSR) passed!" << endl;
        else cout << endl << "testEquality(aCSR,dCSR) failed!" << endl;

        if (testEquality(aCSRList,bCSRList)) cout << "testEquality(aCSRList,bCSRList)) passed!" << endl;
        else cout << endl << "testEquality(aCSRList,bCSRList) failed!" << endl;


        CSRList cCSRList(aCSRList);
        cout << "a: ";
        aCSRList.dump();
        cout << "b: ";
        cCSRList.dump();
        cout << "_______" << endl;

        if (testEquality(aCSRList,cCSRList))
            cout << "testEquality(aCSRList,cCSRList)) passed!" << endl;
        else
            cout << endl << "testEquality(acCSRList,cCSRList) failed!" << endl;

        CSRList dCSRList;
        aCSRList = aCSRList;
        dCSRList.insertAtHead(aCSR);
        dCSRList.insertAtHead(aCSR);
        dCSRList.insertAtHead(aCSR);
        aCSRList = dCSRList;

        if (testEquality(aCSRList,dCSRList))
            cout << "testEquality(aCSRList,dCSRList)) passed!" << endl;
        else
            cout << endl << "testEquality(acCSRList,dCSRList) failed!" << endl;

        cout << endl << aCSRList.getAt(1,2,4) << endl;//returns the value 70

        //cout << endl << dCSRList.getAt(3,2,2) << endl;//throws an exception

        //dCSRList.clear();
        dCSRList.dump();
        dCSRList.insertAtHead(cCSR);
        dCSRList.dump();
        dCSRList.clear();

        dCSRList.insertAtHead(aCSR);
        dCSRList.insertAtHead(aCSR);
        dCSRList.insertAtHead(cCSR);

        cout << dCSRList.averageSparseRatio() << endl;
    }
    catch (exception &e){
        cout << e.what() << endl;
    }
    return 0;
}

bool testEquality(CSR& a, CSR& b){
    return (a == b);
}
bool testEquality(CSRList& a, CSRList& b){
    return (a == b);
}