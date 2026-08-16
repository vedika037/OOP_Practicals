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
    public:
    node* head;
    node* tail;
    list(){
        head=tail=NULL;
    }
    public:
    void push_front(int val){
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
    void push_back(int val){
        node* newnode=new node(val);
        if(head==NULL){
            head=tail=newnode;
            return;
        }
        else{
            tail->next=newnode;
            tail=newnode;
        }
    }
    void pop_front(){
        if(head==NULL){
            cout<<"LL is empty";
            return;
        }
        else{
            node* temp=head;
            head=head->next;
            temp->next=NULL;
            delete temp;
        }
    }
    void pop_back(){
        if(head==NULL){
            cout<<"ll is empty";
            return;
        }
        else{
            node* temp=head;
            while(temp->next!=tail){
                temp=temp->next;000
            }
            temp->next=NULL;
            delete tail;
            tail=temp;
        }}
        void insert(int val, int pos){
            if(pos==0){
                push_front(val);
                return; 
            }
            if(pos<0){
                cout<<"invalid position";
                return;
            }
            node*temp=head;
            for(int i=0;i<pos-1;i++){
                if(temp==NULL){
                    cout<<"invalid position";
                    return;
                }
                temp=temp->next;
            }
            node*newnode=new node(val);
            newnode->next=temp->next;
            temp->next=newnode;
        }
        int search(int key){
            node* temp=head;
            int idx=0;
            while(temp!=NULL){
                if(temp->data==key){
                    return idx;
                }
                temp=temp->next;
                idx++;
            }
            return -1;
        }
    
    void printll(){
        node* temp=head;
        while(temp!=NULL){
            cout<<temp->data<<"->";
            temp=temp->next;
        }
        cout<<"NULL";
    }
};
int main(){
    list l1;
    l1.push_front(10);
    l1.push_front(30);
    l1.push_front(15);
    l1.push_front(24);
    l1.push_front(20);
    l1.push_back(40);
    l1.pop_front();
    l1.pop_back();
    l1.insert(3,2);
    cout<<l1.search(15)<<endl;
    l1.printll();

return 0;
}