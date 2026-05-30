#include <iostream>
#include <string>
#include "bt.cpp"

using namespace std;


class BinarySearchTree : public Binarytree{
    private:
        void deleteFromtree(binarytree* &p){
            binarytree* current;//pointer to traverse the tree
            binarytree* trail;//pointer behind current
            binarytree* temp;//pointer to delete the node
            if(p == NULL){
                cerr<<"Error: the node is NULL\n";
            }else if(p->left_link == NULL && p->right_link == NULL){
                temp = p;
                p = NULL;
                delete temp;
            }else if(p->left_link == NULL){
                temp = p;
                p = temp->right_link;
                delete temp;
            }else if(p->right_link == NULL){
                temp = p;
                p = temp->left_link;
                delete temp;
            }else{
                current = p->left_link;
                trail = NULL;

                while(current ->right_link != NULL){
                    trail = current;
                    current = current->right_link;
                }

                p->data = current->data;
                if(trail == NULL){//current did not move
                    p->left_link = current->left_link;
                }else{
                    trail->right_link = current->left_link;
                }

                delete current;
            }
        }
        void max(binarytree* p){
            binarytree* current;

            if(p == NULL){
                cout<<"Tree empty";
                return;
            }
            current = p;
            while(current->right_link != NULL){
                current = current->right_link;
            }
            cout<<"\nMAX: "<<current->data<<endl;
        }
        void min(binarytree* p){
            binarytree* current;
            if(p == NULL){
                cout<<"\nError: tree empty\n";
                return;
            }
            current = p;
            while(current->left_link != NULL){
                current = current->left_link;
            }
            cout<<"\nMIN: "<<current->data<<endl;
        }

    public:
        bool search(const int& item)const;
        void insertItem(const int& item);
        void deleteItem(const int& item);
        void findMax(){
            max(root);
        }
        void findMin(){
            min(root);
        }

};
bool BinarySearchTree::search(const int& item)const{
    binarytree* current;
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
                current = current->left_link;
            }else{
                current = current->right_link;
            }
        }
    }
    return found;
}
void BinarySearchTree::insertItem(const int& item){
    binarytree* current;
    binarytree* previous;
    binarytree* newNode = new binarytree;
    newNode->data = item;
    newNode->left_link = NULL;
    newNode->right_link = NULL;
    
    if(root == NULL){
        root = newNode;
    }else{
        current = root;
        while(current != NULL){
            previous = current;
            if(current->data == item){
                cerr<<item<<" already exists in our tree\nDuplicates are not allowed!\n";
                delete newNode;
                return;
            }else if(current->data > item){
                current = current->left_link;
            }else{
                current = current->right_link;
            }
        }
        if(previous->data > item){
            previous->left_link = newNode;
        }else{
            previous->right_link = newNode;
        }
    }
}
void BinarySearchTree::deleteItem(const int& item){
    binarytree* current;//pointer to traverse the tree
    binarytree* trail;//pointer behind current
    bool found = false;

    if(root == NULL){
        cout<<"Error: cannot delete from an empty tree\n";
    }else{
        current = root;
        trail = root;

        while(current != NULL && !found){
            if(current->data == item){
                found = true;
            }else{
                trail = current;

                if(current->data > item){
                    current = current->left_link;
                }else{
                    current = current->right_link;
                }
            }
        }
        if(current == NULL){
            cout<<"Item not found\n";
        }else if(found){
            if(current == root){
                deleteFromtree(root);
            }else if(trail->data > item){
                deleteFromtree(trail->left_link);
            }else{
                deleteFromtree(trail->right_link);
            }
        }
    }
}

int main(){
    BinarySearchTree newtree;
    newtree.insertItem(60);
    newtree.insertItem(70);
    newtree.insertItem(30);
    newtree.insertItem(50);
    newtree.insertItem(53);
    newtree.insertItem(80);
    newtree.insertItem(77);
    newtree.displayTree();
    newtree.preOrderTraversal();
    newtree.inOrderTraversal();
    newtree.postOrderTraversal();
    cout<<"\nNode count: "<<newtree.treeNodeCount();
    //cout<<"\nSearch result for 3 in bst(1 = true, 0 = false): "<<newtree.search(3);
    newtree.insertItem(75);
    newtree.insertItem(57);
    newtree.insertItem(35);
    newtree.insertItem(32);
    newtree.insertItem(40);
    newtree.insertItem(48);
    newtree.insertItem(45);
    cout<<"\nMy tree after adding a few items\n";
    newtree.displayTree();
    newtree.preOrderTraversal();
    newtree.inOrderTraversal();
    newtree.postOrderTraversal();
    cout<<"\nNode count: "<<newtree.treeNodeCount();
    newtree.deleteItem(45);
    cout<<"\n\nDeleting 45:\n";
    newtree.displayTree();
    newtree.preOrderTraversal();
    newtree.inOrderTraversal();
    newtree.postOrderTraversal();
    cout<<"\nNode count: "<<newtree.treeNodeCount();
    newtree.deleteItem(40);
    cout<<"\n\nDeleting 40:\n";
    newtree.displayTree();
    newtree.preOrderTraversal();
    newtree.inOrderTraversal();
    newtree.postOrderTraversal();
    cout<<"\nNode count: "<<newtree.treeNodeCount();
    newtree.findMax();
    newtree.deleteItem(80);
    cout<<"\n\nDeleting 80:\n";
    newtree.displayTree();
    newtree.preOrderTraversal();
    newtree.inOrderTraversal();
    newtree.postOrderTraversal();
    cout<<"\nNode count: "<<newtree.treeNodeCount();
    newtree.deleteItem(50);
    cout<<"\n\nDeleting 50:\n";
    newtree.displayTree();
    newtree.preOrderTraversal();
    newtree.inOrderTraversal();
    newtree.postOrderTraversal();
    cout<<"\nNode count: "<<newtree.treeNodeCount();
    newtree.findMax();
    newtree.findMin();

    return 0;
}