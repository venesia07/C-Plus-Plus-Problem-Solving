#include <iostream>
#include <string>
using namespace std;

//creating node structure
struct Node {
    int data; //value of the node
    Node* left; //left pointer to point to left child
    Node* right; //right pointer to point to right child
    bool leftThread; //true if left pointer is a thread to inorder predecessor(no left child), false if left pointer is a real link to a left child
    bool rightThread; //true if right pointer is a thread to inorder successor(no right child), false if right pointer is a real link to a right child
};

//creating a new node
Node* createNewNode(int value) {
    Node* newNode = new Node();
    newNode->data = value; //setting the value of the node to user value 
    newNode->left = nullptr; //initially the node doesnt have a left link
    newNode->right = nullptr; //initiallt the node doesnt have a right link
    newNode->leftThread = true; //initally no left child, so leftThread = true, thus point to inorder predecessor 
    newNode->rightThread = true; //initally no right child, so rightThread = true, thus point to inorder sucessor 
    return newNode;
};


//inserting node into tree
Node* insertInto(Node* rootNode, int value) {
    //checking if the tree is empty
    if (rootNode == nullptr) {
       return createNewNode(value);
    }

    Node* ptr = rootNode; //creating a pointer to the rootNode
    Node* parent = nullptr; //creating a pointer to keep track of the parent node 

    while (ptr != nullptr) {
        //checking if the value to be inserted already exists in the tree
        if (value == ptr->data) {
            cout << "No duplicate values allowed" << endl;
            return rootNode;
        }
        parent = ptr;
        if (value < ptr->data) { //if the value to be inserted is smaller, move to the left side of the tree

            if (!ptr->leftThread) {// if there is a left child
                ptr = ptr->left; //move the pointer to the left child
            }
            else {
                break;
            }
        }

        else{

            if (!ptr->rightThread) {// if there is a right child
                ptr = ptr->right; //move the pointer to the right child
            }
            else {
                break;
            }
        }
    }

        //creating a new node with the value
        Node* newNode = createNewNode(value);

        //if the value of the new node is smaller than the parent nodes value, the node then becomes the left child of the parent 
        if (value < parent->data) {
            newNode->left = parent->left;
            newNode->right = parent;
            parent->leftThread = false;
            parent->left = newNode;
            cout << "Node " << value << " inserted successfully" << endl;
        }
        //if the value of the new node is bigger than the parent nodes value, the node then becomes the right child of the parent 
        else {
            newNode->right = parent->right;
            newNode->left = parent;
            parent->rightThread = false;
            parent->right = newNode;
            cout << "Node " << value << " inserted successfully" << endl;

        }
        return rootNode;
};

Node* deleteNode(Node* root, int key) {
    Node* ptr = root; 
    Node* parent = nullptr;

    //checking if there are nodes in the tree
    if (root == nullptr) {
        cout << "Tree empty, no nodes to search & delete" << endl;
        return root;
    }


    //searching if the node/value exists in the tree to delete 
    while (ptr != nullptr) {
        if (key == ptr->data) { // if node is found, break 
            break;
        }

        parent = ptr;

        //if node/ value is smaller than the data of the current pointer, move left 
        if (key < ptr->data) {
            if (!ptr->leftThread) {
                ptr = ptr->left;
            }
            else {
                cout << "Node " << key << " not found in the tree." << endl;
                return root;
            }
        }
        //if node/ value is bigger than the data of the current pointer, move right 
        else {
            if (!ptr->rightThread) {
                ptr = ptr->right;
            }
            else {
                cout << "Node " << key << " not found in the tree." << endl;
                return root; 
            }
        }
    }

    if (ptr == nullptr) {
        cout << "Node " << key << " not found in the tree." << endl;        return root;
    }


    //logic if node has 2 children 
    if (!ptr->leftThread && !ptr->rightThread) {

        Node* succ = ptr->right;
        Node* succParent = ptr;

        while (!succ->leftThread) {
            succParent = succ;
            succ = succ->left;
        }

        ptr->data = succ->data;          
        ptr = succ;                      
        parent = succParent;
    }

    //Logic if node has only one child 
    Node* child = nullptr;

    if (!ptr->leftThread) {
        child = ptr->left;
    }

    else if (!ptr->rightThread) {
        child = ptr->right;
    }

    if (parent == nullptr) { 
        root = child;
    }
    else if (ptr == parent->left) {
        if (child) parent->left = child;
        else {
            parent->left = ptr->left;
            parent->leftThread = true;
        }
    }
    else {
        if (child) {
            parent->right = child;
        }
        else {
            parent->right = ptr->right;
            parent->rightThread = true;
        }
    }

    delete ptr;
    cout << "Node " << key << " deleted successfully" << endl;
    return root;
}

void inorderTraversal(Node* root) {

    if (root == nullptr) {
        cout << "No elements present in tree" << endl; //if there are no elements/ nodes in the tree
        return;
    }

    Node* ptr = root;

    //start of traversal
    while (ptr != nullptr && !ptr->leftThread) {
        ptr = ptr->left;
    }

    while (ptr != nullptr) {
        cout << ptr->data << " "; // printing data on screen
        //if there is a rightThread, right pointer points to inorder successor
        if (ptr->rightThread) {
            ptr = ptr->right; 
        }
        else {
            ptr = ptr->right; //points to right child
            while (ptr != nullptr && !ptr->leftThread) {
                ptr = ptr->left;
            }
        }
    }
}


int main()
{
    Node* root = nullptr;

    root = insertInto(root, 1);
    root = insertInto(root, 0);
    root = insertInto(root, 4);
    root = deleteNode(root, 4);
    root = deleteNode(root, 3);

    cout << "Traversal: ";
    inorderTraversal(root);
    
}
