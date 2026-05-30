#include<iostream>
#include<string>
#define MAX_SIZE 101
using namespace std;

//int A[MAX_SIZE];
//int top = -1;

class stack{
    private: 
        int* A;
        int top;
    public:
        stack(int size = MAX_SIZE){

            A = new int[size];
            top = -1;
        }
        void push(int x){
            if(top == MAX_SIZE -1){
                cout<<"Error: Stack overflow\n";
                return;
            }
            A[++top] = x;
        }

        void pop(){
            if(top == -1){
                cout<<"Error: The stack is empty\n";
                return;
            }
            top--;
        }
        int Top(){
            return A[top];
        }

        void print(){
            cout<<"Stack:";
            for(int i = 0; i <= top; i++){
                cout<<A[i]<<" ";
            }
            cout<<"\n";
        }
        ~stack(){
            delete A;
            cout<<"\n-----stack destroyed via destructor----\n";
        }
};


int main(){
    stack mystack;
    mystack.push(2);mystack.print();
    mystack.push(4);mystack.print();
    mystack.push(5);mystack.print();
    mystack.push(6);
    mystack.print();
    mystack.pop();
    mystack.push(7);mystack.print();
    mystack.push(12);
    mystack.print();
    
    return 0;
}
