#include<iostream>
using namespace std;
class node{
    public:
    int data;
    node* next;

    node(int val){
        data=val;
        next=NULL;
    }
};
class list{
    node* head;
    node* tail;
    public:
    list(){
    head=tail=NULL;
    }
    public:

    void insertatbegg(int val){
        node* newnode=new node(val);
        if(head==NULL){
            head=tail=newnode;
            return;
        }
        else{
            newnode->next=head;
            head=newnode;
            
        }

    }
    int reverse(){
        node* prev=NULL;
        node* curr=head;
        node* next=NULL;
        while(curr!=NULL){
            next=curr->next;
            curr->next=prev;
            prev=curr;
            curr=next;
        }
        head=prev;

    }
    void printl(){
        node* temp=head;
        while(temp!=NULL){
            cout<<temp->data<<"->";
            temp=temp->next;
        }
        cout<<"NULL";
    }
};

int main(){
    list l;
    l.insertatbegg(10);
    l.insertatbegg(20);
    l.insertatbegg(30);
    l.insertatbegg(40);
    l.insertatbegg(50);
    l.insertatbegg(60);
    l.printl();
    l.reverse();
    l.printl();
    return 0;
} 
