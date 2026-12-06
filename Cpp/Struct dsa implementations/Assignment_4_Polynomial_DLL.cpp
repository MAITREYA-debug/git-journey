#include<iostream>
using namespace std;

struct Node
{
    int coeff;
    int exp;
    Node* prev;
    Node* next;
};

Node* head=NULL;

void insert(int c,int e)
{
    Node* newnode=new Node;
    newnode->coeff=c;
    newnode->exp=e;
    newnode->prev=NULL;
    newnode->next=NULL;

    if(head==NULL)
    {
        head=newnode;
        return;
    }

    Node* temp=head;

    while(temp->next!=NULL)
    {
        temp=temp->next;
    }

    temp->next=newnode;
    newnode->prev=temp;
}

void display()
{
    Node* temp=head;

    cout<<"\nPolynomial: ";

    while(temp!=NULL)
    {
        if(temp!=head && temp->coeff>=0)
            cout<<"+";

        cout<<temp->coeff;

        if(temp->exp>0)
            cout<<"x^"<<temp->exp;

        temp=temp->next;
    }
}

void evaluate(int x)
{
    Node* temp=head;
    int total=0;

    while(temp!=NULL)
    {
        int power=1;

        for(int i=0;i<temp->exp;i++)
        {
            power=power*x;
        }

        total=total+temp->coeff*power;
        temp=temp->next;
    }

    cout<<"\nPolynomial value: "<<total;
}

int main()
{
    int n,c,e,x;

    cout<<"Enter number of terms: ";
    cin>>n;

    for(int i=0;i<n;i++)
    {
        cout<<"Enter coefficient and exponent: ";
        cin>>c>>e;
        insert(c,e);
    }

    display();

    cout<<"\nEnter value of x: ";
    cin>>x;

    evaluate(x);

    return 0;
}
