#include <iostream>
using namespace std;

class Node{
    private:
        int data;
        Node* next;
    public:
        Node(int x){
            data = x;
            next = NULL;
        }
        friend class Deque;
};

class Deque {
private:
    Node* front;
    Node* rear;

public:
    Deque(){
        front = NULL; 
        rear = NULL;
    }

    void insertFront(int x) {
        Node* temp = new Node(x);
        if (front == nullptr) {
            front = rear = temp;
        } else {
            temp->next = front;
            front = temp;
        }
    }

    void insertRear(int x) {
        Node* temp = new Node(x);
        if (rear == nullptr) {
            front = rear = temp;
        } else {
            rear->next = temp;
            rear = temp;
        }
    }

    void deleteFront() {
        if (front == nullptr) {
            cout << "Deque empty\n";
            return;
        }
        Node* temp = front;
        front = front->next;
        if (front == nullptr) 
            rear = nullptr;
        delete temp;
    }

    void deleteRear() {
        if (rear == nullptr) {
            cout << "Deque empty\n";
            return;
        }
        if (front == rear) { // single element
            delete rear;
            front = rear = nullptr;
            return;
        }
        Node* curr = front;
        while (curr->next != rear) 
            curr = curr->next;
        delete rear;
        rear = curr;
        rear->next = nullptr;
    }

    void display() {
        Node* curr = front;
        while (curr != nullptr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << endl;
    }
    ~Deque(){
        Node* temp = front;
        while(temp != NULL){
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
        rear = NULL;
    }
};


int main(){
    Deque d;
    d.insertFront(5); d.display();
    d.insertFront(4); d.display();
    d.insertFront(3); d.display();
    d.insertFront(1); d.display();
    d.insertRear(6); d.display();
    d.insertRear(7); d.display();
    d.insertRear(9); d.display();
    d.deleteFront(); d.display();
    d.deleteRear(); d.display();

    return 0;
}