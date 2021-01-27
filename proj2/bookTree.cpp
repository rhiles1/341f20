#include "bookTree.h"

BookTree::BookTree(){_root=nullptr;}

BookTree::~BookTree(){
    clear(_root);
    _root = nullptr;
}

BNode* BookTree::makeSplay(BNode* root, string key){
    if(root == nullptr || root->_key == key){
        return root;
    }

    if(root->_key > key) {
        if (root->_left == nullptr) {
            return root;
        }
        // zig-zig (left left)
        if (root->_left->_key > key) { // zig-zag (left right)
            root->_left->_left = makeSplay(root->_left->_left, key);
            root = rightRotate(root);
        }
        else if(root->_left->_key < key){ // zig-zag (left right)
            root->_left->_right = makeSplay(root->_left->_right, key);
            if(root->_left->_right != nullptr){
                root->_left = leftRotate(root->_left);
            }
        }
        // second rotation for root
        return (root->_left == nullptr)? root: rightRotate(root);
    }
    else{
        if (root->_right == nullptr) {
            return root;
        }
        if (root->_right->_key > key) {
            root->_right->_left = makeSplay(root->_right->_left, key);
            if(root->_right->_left != nullptr){
                root->_right = rightRotate(root->_right);
            }
        }
        else if(root->_right->_key < key){
            root->_right->_right = makeSplay(root->_right->_right, key);
            root = leftRotate(root);
        }
        return (root->_right == nullptr)? root: leftRotate(root);
    }
}
BNode* BookTree::rightRotate(BNode* x){
    BNode * y = x->_left;
    x->_left = y->_right;
    if(y->_right != nullptr)
        y->_right->_parent = x;

    y->_right = x;
    x->_parent = y;
    return y;
}

BNode* BookTree::leftRotate(BNode* x){
    BNode * y = x->_right;
    x->_right = y->_left;
    if(y->_left != nullptr)
        y->_left->_parent = x;

    y->_left = x;
    x->_parent = y;
    return y;
}

bool BookTree::insert(string key, string author, string text){
    BNode * prevRoot = _root;
    _root = insertHelp(_root, key, author, text);
    if(_root == nullptr){
        cout << "repeat! "<< endl;
        _root = prevRoot;
        return false;
    }
}

BNode* BookTree::insertHelp(BNode* root, string key, string author, string text){
    if(root == nullptr){
        BNode * newNode = new BNode(key, author, text);
        return newNode;
    }

    root = makeSplay(root, key);

    if(root->_key == key){
        return nullptr;
    }

    BNode * newNode = new BNode(key, author, text);

    if(root->_key > key){
        newNode->_right = root;
        root->_parent = newNode;

        newNode->_left = root->_left;
        if(root->_left != nullptr)
            root->_left->_parent = newNode;

        root->_left = nullptr;
    }
    else{
        newNode->_left = root;
        root->_parent = newNode;

        newNode->_right = root->_right;
        if(root->_right != nullptr)
            root->_right->_parent = newNode;

        root->_right = nullptr;
    }

    return newNode;
}


void BookTree::clear(BNode* root){
    if(root == nullptr){
        return;
    }

    clear(root->_left);

    clear(root->_right);

    delete root;
}

void BookTree::inorderHelp(BNode* root, bool verbose) const{
    /***********************************
    *      Do not modify
    * ********************************/
    if (root != nullptr){
        if (verbose){
            cout << "(";
            inorderHelp( root->_left, verbose );
            cout << root->_key << ":" << root->_author;
            root->_tree.dump();
            inorderHelp( root->_right, verbose );
            cout << ")";
        }
        else{
            inorderHelp( root->_left, verbose );
            cout << root->_key;
            inorderHelp( root->_right, verbose );
        }
    }
}

void BookTree::dump(bool verbose) const{
    /***********************************
    *      Do not modify
    * ********************************/
    inorderHelp(_root, verbose);
}

int BookTree::findFrequency(string title, string word){
    BNode * foundNode = searchNodeHelp(_root, title);
    _root = splayHelp(_root, foundNode->_key);
    return foundNode->findFrequency(word);
}

void BookTree::dumpTitle(string title){
    BNode * foundNode = searchNodeHelp(_root, title);
    _root = splayHelp(_root, foundNode->_key);
    foundNode->_tree.dump();
}

int BookTree::searchCount(string title, string word){
    BNode * foundNode = searchNodeHelp(_root, title);
    _root = splayHelp(_root, foundNode->_key);
    return foundNode->searchCount(word);
}

int BookTree::getTextTreeHeight(string title){
    BNode * foundNode = searchNodeHelp(_root, title);
    _root = splayHelp(_root, foundNode->_key);
    return foundNode->getTextTreeHeight();
}

int BookTree::getWordHeight(string title, string word){
    BNode * foundNode = searchNodeHelp(_root, title);
    _root = splayHelp(_root, foundNode->_key);
    return foundNode->getNodeHeight(word);
}

BNode* BookTree::splayHelp(BNode* root, string key){
    root = makeSplay(root, key);
    root->_parent = nullptr;
    return root;
}

BNode * BookTree::searchNodeHelp(BNode * currNode, string title) {
    if(currNode == nullptr){
        throw range_error("Book doesn't exist");
    }

    std::transform (title.begin(), title.end(), title.begin(), ::tolower);
    if(currNode->_key == title){
        return currNode;
    }

    if(currNode->_key > title){
        return searchNodeHelp(currNode->_left, title);
    }
    else{
        return searchNodeHelp(currNode->_right, title);
    }
}

string BookTree::getRootKey(){
    /***********************************
    *      Do not modify
    * ********************************/
    return _root->_key;
}

void BookTree::loadData(string dataFile){
    /***********************************
    *      This function is implemented
    *      to help you. You should't need
    *      to modify it.
    * ********************************/
    //read the entire file at once
    std::ifstream t(dataFile);
    std::stringstream buffer;
    buffer << t.rdbuf();

    //time to parse the information
    string titleDelimiter = "<==>";
    string itemsDeleimiter = "<=>";
    string s = buffer.str();
    size_t pos = 0;
    string token;
    while ((pos = s.find(titleDelimiter)) != string::npos) {
        token = s.substr(0, pos);//token is complete data for one title
        //get the title
        int tempPos = token.find(itemsDeleimiter);
        string title = token.substr(0,tempPos);
        //convert title to lower case
        std::transform (title.begin(), title.end(), title.begin(), ::tolower);
        token.erase(0, tempPos + itemsDeleimiter.length()+1);
        //get the author
        tempPos = token.find(itemsDeleimiter);
        string author = token.substr(0,tempPos);
        //convert author to lower case
        std::transform (author.begin(), author.end(), author.begin(), ::tolower);
        token.erase(0, tempPos + itemsDeleimiter.length()+1);
        //get the text
        string text = token.substr(0,token.length() - 1);//remove last newline
        //clean up the text, remove all non-alphanumeric characters
        for( std::string::iterator iter = text.begin() ; iter != text.end() ; ){
            if( !std::isalnum(*iter) && *iter != ' ')
                iter = text.erase(iter) ;
            else
                ++iter ; // not erased, increment iterator
        }
        //convert text to lower case
        std::transform (text.begin(), text.end(), text.begin(), ::tolower);

        insert(title,author,text);

        //move to info for the next title
        s.erase(0, pos + titleDelimiter.length()+1);
    }
}