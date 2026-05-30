#include <iostream>
#include <string>

using namespace std;

struct binarytree
{
    int data;
    binarytree* right_link;
    binarytree* left_link;
};


class Binarytree{
    private:
        int nodeCount(binarytree* p)const{
            if(p == NULL){
                return 0;
            }
            return (nodeCount(p->left_link) + nodeCount(p->right_link) + 1);
        }
        int leafCount(binarytree* p)const{
            if(p == NULL){
                return 0;
            }
            if(p->left_link == NULL && p->right_link == NULL){
                return 1;
            }
            return (leafCount(p->left_link) + leafCount(p->right_link));
        }
        int max(int x, int y)const{
            if(x>=y){
                return x;
            }else{
                return y;
            }
        }
        int height(binarytree* p)const{
            if(p == NULL){
                return 0;
            }else{
                return (1 + max(height(p->left_link), height(p->right_link)));
            }
        }
        void inOrder(binarytree* p)const{
            if(p != NULL){
                inOrder(p->left_link);
                cout<<p->data<<" ";
                inOrder(p->right_link);
            }
        }
        void postOrder(binarytree* p)const{
        if(p != NULL){
            postOrder(p->left_link);
            postOrder(p->right_link);
            cout<<p->data<<" ";
            }
        }
        void preOrder(binarytree* p)const{
        if(p != NULL){
            cout<<p->data<<" ";
            preOrder(p->left_link);
            preOrder(p->right_link);
            }
        }
        void destroy(binarytree* &p)const{
            if(p != NULL){
                destroy(p->left_link);
                destroy(p->right_link);
                delete p;
                p = NULL;
            }
        }
        void copyTree(binarytree* &copiedTreeroot, binarytree* otherRoot){
            if(otherRoot == NULL){
                copiedTreeroot = NULL;
            }else{
                copiedTreeroot = new binarytree;
                copiedTreeroot->data = otherRoot->data;
                copyTree(copiedTreeroot->left_link, otherRoot->left_link);
                copyTree(copiedTreeroot->right_link, otherRoot->right_link);
            }
        };
        void printNode(binarytree* p){
            if(p == NULL){
                return;
            }
            cout<<p->data<<": ";
            if(p->left_link != NULL){
                cout<<"L-> "<<p->left_link->data;
            }
            if(p->right_link != NULL){
                cout<<" : R-> "<<p->right_link->data;
            }
            cout<<endl;
        }
        void printAll(binarytree* p){
            if(p == NULL) return;

            printNode(p);
            printAll(p->left_link);
            printAll(p->right_link);
        }
        void insertHelper(binarytree*& node) {
            int value;
            cout << "Enter data (-1 to skip): ";
            cin >> value;
            if (value == -1) {
                node = NULL;
                return;
            }

            node = new binarytree;
            node->data = value;
            node->left_link = NULL;
            node->right_link = NULL;

            char choice;
            cout << "Insert left child of " << value << "? (y/n): ";
            cin >> choice;
            if (choice == 'y' || choice == 'Y') {
                insertHelper(node->left_link);
            }

            cout << "Insert right child of " << value << "? (y/n): ";
            cin >> choice;
            if (choice == 'y' || choice == 'Y') {
                insertHelper(node->right_link);
            }
        }


    protected:
        binarytree* root;

    public:
        Binarytree();
        ~Binarytree();
        void destroyTree();
        int treeNodeCount()const;
        int treeHeight()const;
        int treeleafCount()const;
        void preOrderTraversal()const;
        void postOrderTraversal()const;
        void inOrderTraversal()const;
        bool isEmpty()const;
        Binarytree(const Binarytree& other);
        const Binarytree& operator=(const Binarytree& other);
        void displayTree();
        //void insert();
        void insert() {
            insertHelper(root);
        }


};
Binarytree::Binarytree(){
    root = NULL;
}
bool Binarytree::isEmpty()const{
    return (root == NULL);
}
void Binarytree::inOrderTraversal()const{
    cout<<"\nInOrder:\n[ ";
    inOrder(root);
    cout<<" ]";
}
void Binarytree::preOrderTraversal()const{
    cout<<"\nPreOrder:\n[ ";
    preOrder(root);
    cout<<" ]";
}
void Binarytree::postOrderTraversal()const{
    cout<<"\nPostOrder:\n[ ";
    postOrder(root);
    cout<<" ]";
}
int Binarytree::treeHeight()const{
    return height(root);
}
int Binarytree::treeleafCount()const{
    return leafCount(root);
}
int Binarytree::treeNodeCount()const{
    return nodeCount(root);
}
void Binarytree::destroyTree(){
    destroy(root);
}
Binarytree::Binarytree(const Binarytree& other){
    if(other.root == NULL){
        root = NULL;
    }else{
        copyTree(root, other.root);
    }
}
Binarytree::~Binarytree(){
    destroy(root);
    cout<<"\n-------Tree destroyed via destructor-------\n";
}
const Binarytree& Binarytree::operator=(const Binarytree& other){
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
void Binarytree::displayTree(){
    printAll(root);
}

/*int main(){
    Binarytree mytree;
    mytree.insert();
    mytree.displayTree();
    mytree.preOrderTraversal();

    return 0;
}*/