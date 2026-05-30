#include<iostream>
#include<string>

using namespace std;

struct Node{
    int data;
    Node *next;
};

class Linkedlist{
    private:
        Node* head;
        Node* last;
        int count;

    public:
        Linkedlist(){
            last = NULL;
            head = NULL;
            count = 0;
        }
        void addEnd(int x){
            Node* newNode = new Node;
            newNode->data = x;
            newNode->next = NULL;
            if(head == NULL){
                head = newNode;
                last = newNode;
            }else{
                last->next = newNode;
                last = newNode;
            }
            count++;
        }
        void addFront(int x){
            Node* newNode = new Node;
            newNode->data = x;
            if(head == NULL){
                head = last = newNode;
            }else{
                newNode->next = head;
                head = newNode;
            }
            count++;
        }
        void display(){
            Node* temp = head;
            while(temp != NULL){
                cout<<temp->data<<" -> ";
                temp = temp->next;
            }
            cout<<"NULL"<<endl;
        }

        void deleteNodeafterHead(){
            
            if(head == NULL || head->next == NULL){
                cerr<<"Empty!\n";
                return;
            }
            Node* temp = head->next;
            Node* next_of_head_next = head->next->next;
            head->next = next_of_head_next;
            delete temp;
            count--;
        }
        void dispose(){
            Node *current = head;
            while(current != nullptr){
                Node *nextNode = current ->next;
                delete current;
                current = nextNode;
            }
            head = last = nullptr;
            count = 0;
        }
        
        ~Linkedlist(){
            dispose();
            cout<<"\n------------list destroyed via destructor----------";
        }

        //inserting a node at nth position
        void insert(int x, int position){
            Node* temp1 = new Node;
            temp1->data = x;
            temp1->next = NULL;
            if(position == 1){
                temp1->next = head;
                head = temp1;
                count++;
                return;
            }

            Node* temp2 = head;
            for(int i = 0; i < position-2; i++){
                temp2 = temp2->next;//(n-1)th node
            }
            temp1->next = temp2->next;//temp1 points to nth node
            temp2->next = temp1;//nth node(temp2 -> next) is equal to temp1
            count++;
        }

        //deleting a node at the nth position
        void remove(int n){
            Node* temp1 = head;
            if(n == 1){
                head = temp1->next;
                delete temp1;
                count--;
                return;
            }
            for(int i = 0; i < n - 2; i++){
                temp1=temp1->next;//temp1 points to the (n-1)th node
            }
            Node* temp2 = temp1->next;//nth node
            temp1->next = temp2->next;//(n+1)nth node
            delete temp2;
            count--;
        }
        int getCount(){
            return count;
        }

};

int main(){
    /*Linkedlist mylist;
    mylist.addEnd(2);
    mylist.addEnd(9);
    mylist.addEnd(5);
    cout<<"\nMy current list\n";
    mylist.display();
    mylist.addFront(4);
    cout<<"\nMy list now\n";
    mylist.display();*/


    Linkedlist newlist;
    newlist.insert(2,1);
    newlist.insert(3,2);
    cout<<"\nThe new list:\n";
    newlist.display();
    cout<<"Node count is: "<<newlist.getCount()<<"\n";
    newlist.insert(1,1);
    cout<<"\nnew list with head modified:\n";
    newlist.display();
    cout<<"Node count is: "<<newlist.getCount()<<"\n";
    newlist.insert(9,2);
    cout<<"\nmixing things up:\n";
    cout<<"Node count is: "<<newlist.getCount()<<"\n";
    newlist.display();
    cout<<"\ndeleting the second node:\n";
    newlist.remove(2);
    newlist.display();
    cout<<"Node count is: "<<newlist.getCount()<<"\n";

    cout<<"\nDeleting a node after head:\n";
    newlist.deleteNodeafterHead();
    newlist.display();
    cout<<"Node count is: "<<newlist.getCount()<<"\n";
    

    return 0;
}