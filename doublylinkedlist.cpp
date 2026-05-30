#include<iostream>
#include<string>

using namespace std;

struct node{
    int data;
    node* next;
    node* prev;
};

class list{
    private:
        node* head;
        node* tail;
        int count;
    public:
        list(){
            head = NULL;
            tail = NULL;
            count = 0;
        }
        void addEnd(int x){
            node* newNode = new node;
            newNode->data = x;
            newNode->next = NULL;
            newNode->prev = NULL;
            if(head == NULL){
                head = newNode;
                tail = newNode;
            }else{
                tail->next = newNode;
                newNode->prev = tail;
                tail = newNode;
            }
            count++;

        }
        void addBeg(int x){
            node* newNode = new node;
            newNode->data = x;
            newNode->prev = NULL;
            newNode->next = NULL;
            if(head == NULL){
                head = newNode;
                tail = newNode;
            }else{
                newNode->next = head;
                head->prev = newNode;
                head = newNode;
            }
            count++;
        }
        void display(){
            node* temp = head;
            while(temp != NULL){
                cout<<temp->data<<" ";
                temp = temp->next;
            }
            cout<<endl;
        }
        void displayReverse(){
            node*temp = tail;
            while(temp != NULL){
                cout<<temp->data<<" ";
                temp = temp->prev;
            }
            cout<<endl;
        }
        void dispose(){
            node *current = head;
            while(current != NULL){
                node *nextNode = current ->next;
                delete current;
                current = nextNode;
            }
            head = tail = NULL;
            count = 0;
        }

        int getCount(){
            return count;
        }
        
        ~list(){
            dispose();
            cout<<"\n------------list destroyed via destructor----------";
        }
};

int main(){
    list mylist;
    mylist.addEnd(2);
    mylist.addEnd(3);
    mylist.addBeg(1);
    cout<<"My list:\n";
    mylist.display();
    cout<<"My list reversed:\n";
    mylist.displayReverse();
    cout<<"count: "<<mylist.getCount();
    

    return 0;
}