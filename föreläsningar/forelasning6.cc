
class Vector
{
    private:
    int x;
    int y;

};



int main()
{
    Vector V1{};
    Vector v2{V1};


    return 0;
}





//kopieringskonstruktor
Foo(Foo const& other);

//Kopieringstilldelningsoperator
Foo& operator =(Foo const& other);

//Destruktor
Foo();

//Flyttkonstruktor
std::move();

//Flytttilldelningsoperator

//implementera alla 5

//om de inte behövs så ingen



//main.cc
#include "stack.h"
#include stdexcept 

Stack(Stack const& other)
    : first{clone(other.first)}
{
}

Stack& stack::operator=(Stack const& rhs)
{
    Stack tmp{rhs};
    std::swap(first, tmp.first);
    return *this;
}

Stack::–Stack();
{
    while(first != nullptr)
    {
        pop();
    }
}

void Stack::push(int value)
{
   first = new Node{value, first};
}

void Stack::pop()
{   if(first == nullptr) throw std::runtime_error{""}:
    Node* tmp{first};
    first = first->next;
    delete tmp;
}

int Stack::top() const
{
    if(first == nullptr) throw std::runtime_error{""}:
    return first->value;
}

Stack::Node* Stack::clone(Stack::Node* to_clone)
{
    if (to_clone == nullptr) return nullptr;
    return new Node{to_clone->value, clone(to_clone->next)};
}

//implementeringsfil
#include <iostream>
#include "stack.h"


int main()
{
    Stack s{};
    s.push(1);
    s.oush(7);
    std::cout << s.top()<< std::endl;

    Stack s2{s};
    s.pop();
    std::cout << s2.top()<< std::endl;
    return 0;
}


//Header-fil stack.h
#ifndef STACK_H
#define STACK_H
class Stack
{
    public:
        //implementera flyttfunktionerna
        Stack() = default;
        Stack(Stack const& other);
        Stack& operator=(Stack const& rhs);
        –Stack();
        void push(int value);
        void pop();
        int top() const;
    private:

        struct Node
        {
            int value;
            Node* next;
        };

        Node* first{nullptr};
        Node* clone(Node* to_clone);
};
#endif