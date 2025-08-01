#include<iostream>
using namespace std;
class Node{
    public:
        int data;
        Node* next;
        Node(int value){
            data = value;
            next=nullptr;
        }
};
Node* head = nullptr;
void insertAtbeggining(int value){
    Node * newnode = new Node(value);
    newnode->next = head;
    head = newnode;
}
void insertAtEnd(int value){
    Node * newnode = new Node(value);
    if(head==nullptr){
        head = newnode;
    }
    Node * temp = head;
    if (temp != nullptr && temp->next != nullptr) {
    temp = temp->next;
    temp->next = newnode;
}
}
void display(){
    Node* temp = head;
    if(temp==nullptr){
        cout<<"List is empty"<<endl;
        return;
    }
    cout<<"List is:"<<endl;
    while(temp!=nullptr){
        cout<<temp->data<<" ";
        temp = temp->next;
    }
    cout<<"Null";
}     
int main(){
    // Node(10);
    insertAtbeggining(12);
    insertAtbeggining(72);
    insertAtEnd(22);
    display();
    return 0;
}