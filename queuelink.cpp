#include <iostream>
#include <string>
using namespace std;

struct node{
    int data;
    node* next;
};

class  Queue{
    private:
        node* front;
        node* rear;
        int count;

    public:
        Queue(){
            front = NULL;
            rear = NULL;
        }
        void enqueue(int x){
            node* newNode = new node;
            newNode->data = x;
            newNode->next = NULL;
            if(front == NULL && rear == NULL){
                front = newNode;
                rear = newNode;
            }else{
                rear->next = newNode;
                rear = newNode;
            }
            count++;
        }
        void dequeue(){
            node* temp = front;
            if(front == NULL){
                cout<<"\nQueue empty";
                return;
            }
            if(front == rear){
                front = NULL;
                rear = NULL;
            }else{
                front = front->next;
            }
            delete temp;
            count--;
        }
        void display(){
            node*temp = front;
            cout<<"\nQueue: ";
            while(temp != NULL){
                cout<<"-> "<<temp->data;
                temp = temp->next;
            }
        }
        void dispose(){
            node*temp = front;
            while(temp!=NULL){
                node* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
            rear = NULL;
            count = 0;
        }
        ~Queue(){
            dispose();
        }

};

int main(){
    Queue myqueue;
    myqueue.enqueue(4);myqueue.display();
    myqueue.enqueue(5);myqueue.display();
    myqueue.enqueue(6);myqueue.display();
    myqueue.enqueue(4);myqueue.display();
    myqueue.dequeue();myqueue.display();
    myqueue.dequeue();myqueue.display();

    return 0;
}