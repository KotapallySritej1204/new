#include<iostream>
using namespace std;
class Node{
    public:
        int data;
        Node * next;
        Node* prev;
        Node(int value){
            data = value;
            next = nullptr;
            prev = nullptr;
        }
};
Node * head = nullptr;
void insertAtBeggining(int value){
    Node* newnode = new Node(value);
    if(head==nullptr){
        head = newnode;
    }
    newnode->next = head;
    head->prev = newnode;
    head = newnode;
}
void insertAtEnd(int value){
    Node* newnode = new Node(value);
    if(head==nullptr){
        head = newnode;
    }
    Node* temp = head;
   if (temp != nullptr && temp->next != nullptr) {
    temp = temp->next;
    temp->next = newnode;
    newnode->prev = temp;
}
}
void display(){
    Node* temp = head;
    if(temp==nullptr){
        cout<<"List is empty"<<endl;
    }
    cout<<"List is : ";
    while(temp!=nullptr){
        cout<<temp->data<<"<->";
        temp = temp->next;
    }
    cout<<"NULL"<<endl;
}
int main(){
    insertAtBeggining(44);
    insertAtBeggining(87);
    insertAtEnd(80);
    display();
    return 0;
}