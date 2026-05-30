#include <iostream>
#include <string>
using namespace std;


template<class Type>
struct node{
    Type data;
    node<Type>*next;
};

template<class Type>
class stack{
    private:
        node<Type>* top;
        int count;
    public:
        stack(){
            top = NULL;
            count = 0;
        }
        void push(const Type& x){
            node<Type>* newNode = new node<Type>;
            newNode->data = x;
            newNode->next = top;
            top = newNode;
            count++;
        }
        void pop(){
            node<Type>* temp;
            if(top == NULL){
                cout<<"Error: Stack empty\n";
                return;
            }
            temp = top;
            top = top->next;
            delete temp;
            count--;  
        }
        Type Top(){
            if(empty()){
                cout<<"Stack empty, thus saying there is no top element\n";
                throw runtime_error("Stack empty!");
            }
            return (top->data);
        }
        bool empty(){
            return top == NULL;
        }
        void display(){
            node<Type>* temp = top;
            cout<<"stack: ";
            while(temp != NULL){
                cout<<temp->data<<" ";
                temp = temp->next;
            }
            cout<<endl;
        }
        void dispose(){
            node<Type>* temp = top;
            while(temp != NULL){
                node<Type>* nextNode = temp ->next;
                delete temp;
                temp = nextNode;
            }
            top = NULL;
        }
        ~stack(){
            dispose();
            //cout<<"\n---stack destroyed via destructor--\n";
        }

        copyStack(const stack& other){
            node<Type> *newNode, *current, *last;
            if(top != NULL){
                dispose();
            }
            if(other.top == NULL){
                top = NULL;
            }else{
                current = other.top;
                top = new node<Type>;

                top->data = current->data;
                top->next = NULL;
                
                last = top;
                current = current->next;

                while(current != NULL){
                    newNode = new node<Type>;
                    newNode->data = current->data;
                    newNode->next = NULL;
                    last->next = newNode;
                    last = newNode;
                    current = current->next;
                }
            }

        }

        stack& operator=(const stack& other){
            if(this != &other){
                copyStack(other);
            }
            return *this;
        }

};

int main(){
    stack<int> mystack;
    mystack.push(2);mystack.display();
    mystack.push(3);
    mystack.display();
    mystack.pop(); mystack.display();
    mystack.pop(); mystack.display();
    mystack.push(1); mystack.display();
    mystack.push(3); mystack.display();
    mystack.push(7); mystack.display();
    cout<<"\nTesting stack with characters\n";
    stack<char> charstack;
    charstack.push('[');
    charstack.push('{');
    charstack.push('p');
    charstack.push('{');
    charstack.push(']');
    charstack.display();

    return 0;
}