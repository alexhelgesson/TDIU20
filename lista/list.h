#ifndef LIST_H
#define LIST_H

//double linked list

class List
{
    public:
        List(); //konstruktor
        ~List(); //destruktor


    private:

        struct Node
        {
            int value;
            Node* next;
            Node* prev;
        };
        Node* head;
        Node* tail;

};


#endif