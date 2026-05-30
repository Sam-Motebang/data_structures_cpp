#include <iostream>
#include <string>

using namespace std;

struct node
{
    int data;
    int bfactor;
    node* left;
    node* right;
};


class AVL{
    private:
        node* root;
        int max(int x, int y)const{
            if(x >= y){
                return x;
            }else return y;
        }
    
        void destroy(node* &p)const{
            if(p != NULL){
                destroy(p->left);
                destroy(p->right);
                delete p;
                p = NULL;
            }
        }
        void copyTree(node* &copiedTreeroot, node* otherRoot){
            if(otherRoot == NULL){
                copiedTreeroot = NULL;
            }else{
                copiedTreeroot = new node;
                copiedTreeroot->data = otherRoot->data;
                copiedTreeroot->bfactor = otherRoot->bfactor;
                copiedTreeroot->left = NULL;
                copiedTreeroot->right = NULL;
                copyTree(copiedTreeroot->left, otherRoot->left);
                copyTree(copiedTreeroot->right, otherRoot->right);
            }
        };
        
        void insertIntoAVL(node*& root, node* newNode, bool& isTaller) {
            if (root == NULL) {
                root = newNode;
                isTaller = true;
            }
            else if (newNode->data == root->data) {
                cerr << "No duplicates are allowed." << endl;
                delete newNode;
                isTaller = false;
            }
            else if (newNode->data < root->data) {
                insertIntoAVL(root->left, newNode, isTaller);
                if (isTaller) {
                    switch (root->bfactor) {
                        case -1:
                            balanceFromLeft(root);
                            isTaller = false;
                            break;
                        case 0:
                            root->bfactor = -1;
                            isTaller = true;
                            break;
                        case 1:
                            root->bfactor = 0;
                            isTaller = false;
                            break;
                    }
                }
            }
            else {
                insertIntoAVL(root->right, newNode, isTaller);
                if (isTaller) {
                    switch (root->bfactor) {
                        case -1:
                            root->bfactor = 0;
                            isTaller = false;
                            break;
                        case 0:
                            root->bfactor = 1;
                            isTaller = true;
                            break;
                        case 1:
                            balanceFromRight(root);
                            isTaller = false;
                            break;
                    }
                }
            }
        }
        void postOrder(node* root)const{
            if(root != NULL){
                postOrder(root->left);
                postOrder(root->right);
                cout<<root->data<<" ";
            }
        }
        void preOrder(node* root)const{
            if(root != NULL){
                cout<<root->data<<" ";
                preOrder(root->left);
                preOrder(root->right);
            }
        }
        void inOrder(node* root)const{
            if(root != NULL){
                inOrder(root->left);
                cout<<root->data<<" ";
                inOrder(root->right);
            }
        }
        void displayIndented(node* root, int space = 0, int indent = 4)const{
            if (root == nullptr) return;

            space += indent;

            displayIndented(root->right, space);
            cout << string(space - indent, ' ') << root->data << endl;
            displayIndented(root->left, space);
        }
        void ll_rotation(node*& root) {
            rotateToRight(root); // LL: single right rotation
        }

        void rr_rotation(node*& root) {
            rotateToLeft(root);  // RR: single left rotation
        }

        void lr_rotation(node*& root) {
            rotateToLeft(root->left); // convert to LL
            rotateToRight(root);      // then rotate
        }

        void rl_rotation(node*& root) {
            rotateToRight(root->right); // convert to RR
            rotateToLeft(root);         // then rotate
        }

    public:
        AVL();
        ~AVL();
        AVL(const AVL& other);
        const AVL& operator=(const AVL& other);
        int height(node* root)const;
        int nodeCount(node* root)const;
        int leafCount(node* root)const;
        void destroyTree();
        void postOrderTraversal()const;
        void preOrderTraversal()const;
        void inOrderTraversal()const;
        bool isEmpty()const;
        void displayTree();
        bool search(const int& item)const;
        void rotateToLeft(node* &root);
        void rotateToRight(node* &root);
        void balanceFromLeft(node* &root);
        void balanceFromRight(node* &root);
        void insert(int value);
        int getHeight()const{ 
            return height(root); 
        }
        int getNodeCount()const { 
            return nodeCount(root); 
        }
        int getLeafCount()const{
             return leafCount(root); 
        }
};

AVL::AVL(){
    root = NULL;
}
AVL::~AVL(){
    destroy(root);
    cout<<"\n-------Tree destroyed via destructor-------\n";
}
bool AVL::isEmpty()const{
    return (root == NULL);
}
void AVL::inOrderTraversal()const{
    cout<<"\nInOrder:\n[ ";
    inOrder(root);
    cout<<" ]";
}
void AVL::preOrderTraversal()const{
    cout<<"\nPreOrder:\n[ ";
    preOrder(root);
    cout<<" ]";
}
void AVL::postOrderTraversal()const{
    cout<<"\nPostOrder:\n[ ";
    postOrder(root);
    cout<<" ]";
}
int AVL::height(node* root)const{
        if(root == NULL) return 0;
        else{
            return (max(height(root->left), height(root->right)) + 1);
        }
}
int AVL::leafCount(node* root)const{
        if(root == NULL){
            return 0;
        }
        if(root->left == NULL && root->right == NULL){
            return 1;
        }
        return (leafCount(root->left) + leafCount(root->right));
}
int AVL::nodeCount(node* root)const{
        if(root == NULL){
            return 0;
        }
        return (nodeCount(root->left) + nodeCount(root->right) + 1);
}
void AVL::destroyTree(){
    destroy(root);
}
AVL::AVL(const AVL& other){
    if(other.root == NULL){
        root = NULL;
    }else{
        copyTree(root, other.root);
    }
}
const AVL& AVL::operator=(const AVL& other){
    if(this != &other){
        if(root != NULL){
            destroy(root);
        }
        if(other.root == NULL){
            root = NULL;
        }else{
            copyTree(root, other.root);
        }
    }
    return *this;
}
void AVL::displayTree(){
    displayIndented(root);
}

bool AVL::search(const int& item)const{
    node* current;
    bool found = false;
    if(root == NULL){
        cerr<<"Tree empty!";
        return false;
    }else{
        current = root;
        while(current != NULL && !found){
            if(current->data == item){
                found = true;
            }else if(current->data > item){
                current = current->left;
            }else{
                current = current->right;
            }
        }
    }
    return found;
}
void AVL::rotateToLeft(node* &root){
    node* p; //pointer to the root of right subtree
    if(root == NULL){
        cerr<<"ERROR!\n";
    }else if(root->right == NULL){
        cerr<<"ERROR!\nNo right tree to rotate\n";
    }else{
        p = root->right;
        root->right = p->left;
        p->left = root;
        root = p;
    }
}
void AVL::rotateToRight(node* &root){
    node* p; //pointer to the root of left subtree
    if(root == NULL){
        cerr<<"ERROR!\n";
    }else if(root->left == NULL){
        cerr<<"ERROR!\nNo left tree to rotate\n";
    }else{
        p = root->left;
        root->left = p->right;
        p->right = root;
        root = p;
    }
}
void AVL::balanceFromLeft(node* &root){
    node* p;
    node* w;

    p = root->left;//pointer to the left subtree of root
    
    switch(p->bfactor)
    {
        case -1: // LL Rotation
            root->bfactor = 0;
            p->bfactor = 0;
            ll_rotation(root);
            break;

        case 0:
            cerr << "Error! Cannot balance from left\n";
            break;

        case 1: // LR Rotation
            node* w = p->right;
            switch(w->bfactor) {
                case -1: 
                    root->bfactor = 1; 
                    p->bfactor = 0; 
                    break;
                case 0:  
                    root->bfactor = 0; 
                    p->bfactor = 0; 
                    break;
                case 1:  
                    root->bfactor = 0; 
                    p->bfactor = -1; 
                    break;
            }
            w->bfactor = 0;
            lr_rotation(root);
            break;

    }
}
void AVL::balanceFromRight(node* &root){
    node* p;
    node* w;

    p = root->right;

    switch(p->bfactor)
    {
        case -1: // RL Rotation
            w = p->left;
            switch(w->bfactor) {
                case -1: 
                    root->bfactor = 0; 
                    p->bfactor = 1; 
                    break;
                case 0:  
                    root->bfactor = 0; 
                    p->bfactor = 0; 
                    break;
                case 1:  
                    root->bfactor = -1; 
                    p->bfactor = 0; 
                    break;
            }
            w->bfactor = 0;
            rl_rotation(root);
            break;

        case 0:
            cerr << "Error! Cannot balance from right\n";
            break;

        case 1: // RR Rotation
            root->bfactor = 0;
            p->bfactor = 0;
            rr_rotation(root);
            break;
    }
}
void AVL::insert(int value){
    node* newNode = new node;
    newNode->data = value;
    newNode->bfactor = 0;
    newNode->left = NULL;
    newNode->right = NULL;

    bool isTaller = false;
    insertIntoAVL(root, newNode, isTaller);
}


int main(){
    AVL myavl;
    myavl.insert(20);
    myavl.insert(15);
    myavl.insert(30);
    myavl.insert(35);
    myavl.insert(32);
    myavl.insert(17);
    myavl.insert(5); myavl.displayTree(); cout<<"\n"; 
    myavl.preOrderTraversal();
    myavl.inOrderTraversal();
    myavl.postOrderTraversal();
    cout<<"\n\nAdding some unbalancing values to check our balancing factor in play:\n\n";
    myavl.insert(40);
    myavl.insert(37); myavl.displayTree(); cout<<"\n";
    myavl.preOrderTraversal();
    myavl.inOrderTraversal();
    myavl.postOrderTraversal();
    cout<<"\nMore balancing\n";
    myavl.insert(45); myavl.displayTree(); cout<<"\n";
    myavl.preOrderTraversal();
    myavl.inOrderTraversal();
    myavl.postOrderTraversal();

    cout<<"\n\n\tnew tree\n\n";
    AVL newtree;
    newtree.insert(13); 
    newtree.insert(5); 
    newtree.insert(15); 
    newtree.insert(4); 
    newtree.insert(16); 
    newtree.insert(3); 
    newtree.insert(10); 
    newtree.insert(8); 
    newtree.insert(11); newtree.displayTree();
    cout<<"\n\tInserting 9\n\n";
    newtree.insert(9); newtree.displayTree();

    return 0;
}