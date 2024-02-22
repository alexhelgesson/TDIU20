#include <iostream>
#include <iomanip>
#include <string>
#include "list.h"
#include <sstream>
#include <stdexcept>
#include <vector>


List::List()
{   
    create_sentinel();
}
List::List(std::initializer_list<int> const list)
{
    create_sentinel();
   for(int i : list)
   {
        insert(i);
   } 
}

List::~List()
{
   Node* current = head;
   while(current != nullptr)
   {
        Node* next = current->next;
        delete current;
        current = next;
   }
}

List:: List(List const& other)
{
    create_sentinel();
    Node* current = other.head->next;
    while(current != other.tail)
    {
        insert(current->value);
        current = current->next;
    }
}

List::List &operator=(List const &other)
{
    List copy{other};
    std::swap(head, copy.head);
    std::swap(tail, copy.tail);

    return *this;
}

List::List&operator=(List && other)
{
    if(this != &other)
    {

    }

}

void create_sentinel()
{
    head = new Node(0, nullptr, nullptr);
    tail = new Node(0, head, nullptr);
    head->next = tail;
}

void List::insert(int const value)
{
    Node* current{head};
    while(value > current->next->value && current->next != tail)
    {
        current = current->next;
    }
    
    insert_before(value, current);
}

void List::insert_before(int const value, Node* current)
{
    Node* to_insert = new Node(value, current, current->next);
    to_insert->prev->next = to_insert;
    to_insert->next->prev = to_insert;
}

List::Node* List::find_node(int const i) const
{   
    Node* index_node{head};
    
    if(i < 0)
    {
        throw std::logic_error("Invalid input");
    }

    for(int j{}; j < i; j++)
    {
       index_node = index_node->next;
       if(index_node == nullptr)
       {
            throw std::logic_error("Invalid input");
       }
    }
    return index_node;
}

void List::delete_object(int i)
{
    Node* to_remove{find_node(i)};
    to_remove->prev->next = to_remove->next; 
    to_remove->next->prev = to_remove->prev;
}


std::string List::print_list()
{  
    std::ostringstream oss;
    Node* current = head;

    while(current != nullptr)
    {
        oss << current->value << ' ';
        current = current->next;
    }
    return oss.str();
}

int main()
{
    return 0;
}