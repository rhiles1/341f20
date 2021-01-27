#include "wordTree.h"

WordTree::~WordTree(){
     clearTree(_root);
     _root = nullptr;
}

void WordTree::updateHeight(Node *aNode) {
    if(aNode == nullptr){
        return;
    }
    updateHeight(aNode->_left);
    updateHeight(aNode->_right);

    int leftHeight;
    int rightHeight;

    if(aNode->_left == nullptr)
        leftHeight = -1;
    else
        leftHeight = aNode->_left->_height;

    if(aNode->_right == nullptr)
        rightHeight = -1;
    else
        rightHeight = aNode->_right->_height;

    aNode->_height = 1 + max(leftHeight, rightHeight);
}

void WordTree::clearTree(Node* aNode){
    if(aNode == nullptr){
        return;
    }

    clearTree(aNode->_left);

    clearTree(aNode->_right);

    delete aNode;
}

void WordTree::inOrder(Node* aNode, std::ostream& ostr){
    /***********************************
     *      Do not modify
     * ********************************/
    if (aNode != nullptr){
        ostr << "[";
        inOrder(aNode->_left, ostr);
        ostr << aNode->_value << ":" << aNode->_count << ":" << aNode->_height;
        inOrder(aNode->_right, ostr);
        ostr << "]";
    }
}

Node* WordTree::find(Node* aNode, const string& element){
    if(aNode->_value == element){
       return aNode;
    }
    if(aNode->_value < element){
        return find(aNode->_right, element);
    }
    if(aNode->_value > element){
        return find(aNode->_left, element);
    }
    return nullptr;
}

Node* WordTree::find(const string& element){
    if(_root == nullptr || _root->_value == element){
        return _root;
    }
    if(_root->_value < element){
        return find(_root->_right, element);
    }
    if(_root->_value > element){
        return find(_root->_left, element);
    }


}

Node* WordTree::leftRotation(Node* aNode){
    Node * grandParent = aNode;
    Node * parent = aNode->_right;
    Node * child = aNode->_right->_right;

    Node * childZero = grandParent->_left; // stays same
    Node * childOne = parent->_left;
    if(child != nullptr){
        Node * childTwo = child->_left; // stays same
        Node * childThree = child->_right; // stays same
    }

    if(grandParent == _root){
        _root = parent;
    }
    else if(grandParent->_parent->_right == grandParent){
        grandParent->_parent->_right = parent;
    }
    else if(grandParent->_parent->_left == grandParent){
        grandParent->_parent->_left = parent;
    }
    parent->_left = grandParent;
    parent->_parent = grandParent->_parent;

    grandParent->_right = childOne;
    if(childOne != nullptr)
        childOne->_parent = grandParent;
    grandParent->_parent = parent;

    grandParent->_height = 0;
    parent->_height = 1;
    if(child != nullptr)
        child->_height = 0;

    return parent;
}

Node* WordTree::rightRotation(Node* aNode){
    Node * grandParent = aNode;
    Node * parent = aNode->_left;
    Node * child = aNode->_left->_left;

    if(child != nullptr){
        Node * childZero = child->_left; // stays same
        Node * childOne = child->_right; //stays same
    }
    Node * childTwo = parent->_right;
    Node * childThree = grandParent->_right; // stays same

    if(grandParent == _root){
        _root = parent;
    }
    else if(grandParent->_parent->_left == grandParent){
        grandParent->_parent->_left = parent;
    }
    else if(grandParent->_parent->_right == grandParent){
        grandParent->_parent->_right = parent;
    }

    parent->_right = grandParent;
    parent->_parent = grandParent->_parent;

    grandParent->_left = childTwo;
    if(childTwo != nullptr)
        childTwo->_parent = grandParent;
    grandParent->_parent = parent;

    grandParent->_height = 0;
    parent->_height = 1;
    if(child != nullptr)
        child->_height = 0;

    return parent;
}

int WordTree::autoCheckBalance(Node* aNode){
    int balance = 0;
    Node * currNode = aNode;
    while(abs(balance) <= 1 && currNode != nullptr){
        balance = checkBalance(currNode);
        if(abs(balance) <= 1)
            currNode = currNode->_parent;
    }
}

Node* WordTree::checkBalanceHelper(Node* aNode){
    Node * currNode = aNode;

    int balance = 0;
    while(currNode != nullptr && abs(balance) <= 1){
        balance = checkBalance(currNode);
        if(abs(balance) <= 1)
            currNode = currNode->_parent;
    }
    return currNode;
}

int WordTree::checkBalance(Node* aNode){
    int leftHeight;
    int rightHeight;
    int balance;

    if(aNode->_left == nullptr)
        leftHeight = -1;
    else
        leftHeight = aNode->_left->_height;

    if(aNode->_right == nullptr)
        rightHeight = -1;
    else
        rightHeight = aNode->_right->_height;

    return leftHeight - rightHeight;
}

Node* WordTree::reBalance(Node* aNode, string key){ // add key
    int balance = autoCheckBalance(aNode);

    string aNodeLValue = "";
    string aNodeRValue = "";

    if(aNode->_left != nullptr)
        aNodeLValue = aNode->_left->_value;
    if(aNode->_right != nullptr)
        aNodeRValue = aNode->_right->_value;

    // identify which rotation
    // right right
    if(balance < -1 && key > aNodeRValue){
        cout << "right right" << endl;
        return leftRotation(aNode); // this is wrong, left rotation should take in the lowest problem node
    }

    // left left
    if(balance > 1 && key < aNodeLValue){
        cout << "left left" << endl;
        return rightRotation(aNode);
    }

    // right left
    if(balance < -1 && key < aNodeRValue){
        cout << "right left" << endl;
        aNode->_right = rightRotation(aNode->_right);
        return leftRotation(aNode);
    }

    //left right
    if(balance > 1 && key > aNodeLValue){
        cout << "left right" << endl;
        aNode->_left = leftRotation(aNode->_left);
        return rightRotation(aNode);
    }
}

void WordTree::insert(const string& element){
    Node * justInserted = insert(element, _root);

    if(justInserted != nullptr){
        // Update height
        updateHeight(_root); // make this traverse all the nodes

        // Check balance
        Node* unBalancedNode = checkBalanceHelper(justInserted);

        if(unBalancedNode != nullptr){
            Node * newSubTreeRoot = reBalance(unBalancedNode, element);
            newSubTreeRoot;
        }
        updateHeight(_root);
    }
}

Node* WordTree::insert(const string& element, Node*& aNode){
    if(_root == nullptr){
        Node * newNode = new Node(element);
        setParent(newNode, aNode);
        return _root = newNode;
    }
    if(element == aNode->_value){
        aNode->_count++;
        return nullptr;
    }
    if(element < aNode->_value){
        if(aNode->_left == nullptr){
            Node * newNode = new Node(element);
            setParent(newNode, aNode);
            return aNode->_left = newNode;
        }
        else{
            return insert(element, aNode->_left);
        }
    }
    else{
        if(aNode->_right == nullptr){
            Node * newNode = new Node(element);
            setParent(newNode, aNode);
            return aNode->_right = newNode;
        }
        else{
            return insert(element, aNode->_right);
        }
    }
}

void WordTree::setParent(Node* childNode, Node* parentNode) {
    childNode->_parent = parentNode;
    childNode->_count = 1;
}

void WordTree::dump(std::ostream& ostr){
    /***********************************
     *      Do not modify
     * ********************************/
    inOrder(_root, ostr);
}

int WordTree::searchCount(string word){
    if(_root == nullptr || _root->_value == word){
        return 0;
    }
    if(_root->_value < word){
        return searchCountHelp(_root->_right, word, 0);
    }
    if(_root->_value > word){
        return searchCountHelp(_root->_left, word, 0);
    }
}

int WordTree::searchCountHelp(Node* aNode, string word, int counter){
    if(aNode->_value == word){
        return ++counter;
    }
    if(aNode->_value < word){
        return searchCountHelp(aNode->_right, word, ++counter);
    }
    if(aNode->_value > word){
        return searchCountHelp(aNode->_left, word, ++counter);
    }
    return -1;
}

int WordTree::getRootHeight(){
    if(_root == nullptr){
        throw range_error("tree is empty");
    }

    return _root->_height;
}

int WordTree::getNodeHeight(string word){
    if(_root == nullptr){
        throw range_error("tree is empty");
    }
    if(_root->_value == word){
        return _root->_height;
    }
    if(_root->_value < word){
        return getNodeHeightHelp(_root->_right, word);
    }
    if(_root->_value > word){
        return getNodeHeightHelp(_root->_left, word);
    }
}

int WordTree::getNodeHeightHelp(Node* aNode, string word){
    if(aNode->_value == word){
        return aNode->_height;
    }
    if(aNode->_value < word){
        return getNodeHeightHelp(aNode->_right, word);
    }
    if(aNode->_value > word){
        return getNodeHeightHelp(aNode->_left, word);
    }
    return -1;
}
