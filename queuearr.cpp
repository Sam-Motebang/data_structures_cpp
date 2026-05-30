//implementing a queque with arrays

#include <iostream>
#include <string>
#define MAX_SIZE 10
using namespace std;

int A[MAX_SIZE];
int front = -1;
int rear = -1;

bool isEmpty(){
    return (front == -1 && rear == -1);
}
bool isFull(){
    //return (MAX_SIZE == rear);
    return (((rear + 1) % MAX_SIZE) == front);
}

int Front(){
    if(isEmpty()){
        return -1;
    }else{
        //cout<<"front value: "<<A[front];
        return A[front];
    }
}

void Enqueue(int x){
    if(isFull()){
        cout<<"Queue full";
        return;
    }else if(isEmpty()){
        front = 0;
        rear = 0;
    }else{
        rear = (rear + 1) % MAX_SIZE;
    }
    A[rear] = x;
}

void Dequeue(){
    if(isEmpty()){
        cout<<"\nQueue is empty\n";
        return;
    }else if(rear == front){
        front = -1;
        rear = - 1;
    }else{
        front = (front + 1) % MAX_SIZE;
        //rear = (rear - 1 ) % (MAX_SIZE - 1);
    }
   
}

void print(){
    if(isEmpty()){
        cout<<"\nQueue empty\n";
        return;
    }
    int i = front;
    cout<<"\nQueue: ";
    while (true) {
        cout << A[i] << " ";
        if (i == rear) break;  // Stop after printing rear
        i = (i + 1) % MAX_SIZE;
    }
    cout << endl;
}


int main(){
    Enqueue(1); print();
    Enqueue(2); print();
    Enqueue(3); print();
    Dequeue(); print();
    Dequeue(); print();
    Dequeue(); print();
    Dequeue();
    Enqueue(4); print();
    Enqueue(10); print();
    Enqueue(7); print();
    Enqueue(15); print();
    cout<<"\nFront: "<<Front();

    delete[] A;
    

    return 0;
}