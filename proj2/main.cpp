#include "bookTree.cpp"
#include "bNode.cpp"


#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

int main(){
    try {
//    BookTree aTree;
//    aTree.loadData("data.txt");
//    cout << "Frequency of tinsmith in The Wonderful Wizard of Oz: " << endl;
//    cout << "\t" << aTree.findFrequency("the wonderful wizard of oz","tinsmith") << endl << endl;
//    cout << "Count of search operation for tinsmith in The Wonderful Wizard of Oz: " << endl;
//    cout << "\t" << aTree.searchCount("the wonderful wizard of oz","tinsmith") << endl << endl;
//    cout << "Height of the node containing tinsmith in The Wonderful Wizard of Oz: " << endl;
//    cout << "\t" << aTree.getWordHeight("the wonderful wizard of oz","tinsmith") << endl << endl;
//    cout << "Height of word tree for The Wonderful Wizard of Oz: " << endl;
//    cout << "\t" << aTree.getTextTreeHeight("the wonderful wizard of oz") << endl << endl;
//    cout << "Dumping the word tree for The Wonderful Wizard of Oz:" << endl << endl;
//    aTree.dumpTitle("the wonderful wizard of oz");
//    cout << endl;

//    WordTree  wordtree1;
//    wordtree1.insert("a");
//    wordtree1.insert("b");
//    wordtree1.insert("c");
//    wordtree1.insert("d");
//    wordtree1.insert("e");
//    wordtree1.insert("f");
//    wordtree1.insert("g");
//    wordtree1.insert("h");
//    wordtree1.insert("i");
//    wordtree1.insert("j");
//    wordtree1.insert("k");
//    wordtree1.insert("l");

//    wordtree1.insert("z");
//    wordtree1.insert("y");
//    wordtree1.insert("x");
//    wordtree1.insert("w");
//    wordtree1.insert("v");
//    wordtree1.insert("u");
//    wordtree1.insert("t");
//    wordtree1.insert("s");
//    wordtree1.insert("r");
//    wordtree1.insert("q");
//    wordtree1.insert("p");
//    wordtree1.insert("o");

//    wordtree1.insert("b");
//    wordtree1.insert("a");
//    wordtree1.insert("e");
//    wordtree1.insert("g");
//    wordtree1.insert("f");

//    wordtree1.insert("d");
//    wordtree1.insert("b");
//    wordtree1.insert("c");

//    wordtree1.insert("z");
//    wordtree1.insert("x");
//    wordtree1.insert("c");
//    wordtree1.insert("v");
//    wordtree1.insert("b");
//    wordtree1.insert("n");
//    wordtree1.insert("m");
//    wordtree1.insert("a");
//    wordtree1.insert("s");
//    wordtree1.insert("d");
//    wordtree1.insert("f");
//    wordtree1.insert("g");
//    wordtree1.insert("h");
//    wordtree1.insert("j");
//    wordtree1.insert("k");
//    wordtree1.insert("l");
//    wordtree1.insert("q");
//    wordtree1.insert("w");
//    wordtree1.insert("e");
//    wordtree1.insert("r");
//    wordtree1.insert("t");
//    wordtree1.insert("y");
//    wordtree1.insert("u");
//    wordtree1.insert("i");
//    wordtree1.insert("o");
//    wordtree1.insert("p");
//
//    cout << wordtree1.find("g")->getValue() << endl;
//    cout << wordtree1.getNodeHeight("k") << endl;
//    cout << wordtree1.searchCount("t") << endl;

//
//
//    BNode bnode1("key", "author", "z x c v b n m a s d f g h j k l q w e r t y u i o p n n");
//
//    cout << "***************" << endl;
//
//    cout << bnode1.findFrequency("z") << endl;

        BookTree aTree;
        aTree.loadData("data.txt");
//    aTree.insertHelp(aTree.getRoot(), "ab", "asasa", "asdsadsadsad");
//    aTree.insertHelp(aTree.getRoot(), "aa", "asasa", "asdsadsadsad");
//    aTree.insertHelp(aTree.getRoot(), "ac", "asasa", "asdsadsadsad");


//        cout << aTree.getTextTreeHeight("Great Expectations") << endl;
//        cout << aTree.searchCount("Great Expectations", "the") << endl;
//        cout << aTree.getWordHeight("Great Expectations", "the") << endl;
//        cout << aTree.findFrequency("Great Expectations", "the") << endl;

//    aTree.dumpTitle("Great Expectations");
    }
    catch (exception) {
        exit(1);
    }

    return 0;
}

//TODO: error cases, increased testing
//TODO: fix memory leaks when throwing exceptions