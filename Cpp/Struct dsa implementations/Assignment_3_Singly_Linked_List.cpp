#include<iostream>
using namespace std;

struct Node
{
    int data;
    struct Node* next;
};

struct Node* head=NULL;

void insert_at_beginning(int value)
{
    Node* newnode=new Node;
    newnode->data=value;
    newnode->next=head;
    head=newnode;
}

void insert_at_end(int value)
{
    if(head==NULL)
    {
        insert_at_beginning(value);
        return;
    }

    Node* newnode=new Node;
    newnode->data=value;
    newnode->next=NULL;

    Node* temp=head;
    while(temp->next!=NULL)
    {
        temp=temp->next;
    }
    temp->next=newnode;
}

void insert_at_position(int value, int pos)
{
    if(pos==1)
    {
        insert_at_beginning(value);
        return;
    }

    Node* temp=head;
    int current=1;
    while(temp!=NULL && current+1<pos)
    {
        temp=temp->next;
        current++;
    }

    if(pos<1 || temp==NULL)
    {
        cout<<"Invalid position"<<endl;
        return;
    }

    Node* newnode=new Node;
    newnode->data=value;
    newnode->next=temp->next;
    temp->next=newnode;
}

void delete_at_beginning()
{
    if(head==NULL)
    {
        cout<<"Linked list is empty"<<endl;
        return;
    }

    Node* temp=head;
    head=head->next;
    delete temp;
}

void delete_at_end()
{
    if(head==NULL || head->next==NULL)
    {
        delete_at_beginning();
        return;
    }

    Node* temp=head;
    while(temp->next->next!=NULL)
    {
        temp=temp->next;
    }

    delete temp->next;
    temp->next=NULL;
}

void delete_at_position(int pos)
{
    if(pos==1)
    {
        delete_at_beginning();
        return;
    }
    
    Node* temp=head;
    int current=1;
    while(temp!=NULL && current+1<pos)
    {
        temp=temp->next;
        current++;
    }
    
    if(pos<1 || temp==NULL || temp->next==NULL)
    {
        cout<<"Invalid position"<<endl;
        return;
    }

    Node* node_to_delete=temp->next;
    temp->next=node_to_delete->next;
    delete node_to_delete;
}

void search(int value)
{
    Node* temp=head;
    int pos=1;

    while(temp!=NULL)
    {
        if(temp->data==value)
        {
            cout<<"Value found at position "<<pos<<endl;
            return;
        }
        temp=temp->next;
        pos++;
    }

    cout<<"Value not found"<<endl;
}

void display()
{
    if(head==NULL)
    {
        cout<<"Linked list is empty"<<endl;
        return;
    }

    Node* temp=head;
    while(temp!=NULL)
    {
        cout<<temp->data<<" ";
        temp=temp->next;
    }
    cout<<endl;
}

int main()
{
    int choice, value, pos;

    while(true)
    {
        cout<<"\n1. Insert at beginning\n2. Insert at end";
        cout<<"\n3. Insert at position\n4. Delete at beginning";
        cout<<"\n5. Delete at end\n6. Delete at position";
        cout<<"\n7. Search\n8. Display\n9. Exit";
        cout<<"\nEnter choice: ";

        if(!(cin>>choice) || choice==9)
            break;

        switch(choice)
        {
            case 1:
                cout<<"Enter value: ";
                if(cin>>value)
                    insert_at_beginning(value);
                break;
            case 2:
                cout<<"Enter value: ";
                if(cin>>value)
                    insert_at_end(value);
                break;
            case 3:
                cout<<"Enter value and position: ";
                if(cin>>value>>pos)
                    insert_at_position(value,pos);
                break;
            case 4:
                delete_at_beginning();
                break;
            case 5:
                delete_at_end();
                break;
            case 6:
                cout<<"Enter position: ";
                if(cin>>pos)
                    delete_at_position(pos);
                break;
            case 7:
                cout<<"Enter value: ";
                if(cin>>value)
                    search(value);
                break;
            case 8:
                display();
                break;
            default:
                cout<<"Invalid choice"<<endl;
        }
    }

    while(head!=NULL)
    {
        delete_at_beginning();
    }

    return 0;
}
