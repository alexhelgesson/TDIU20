#ifndef LIST_H
#define LIST_H
#include <vector>



//double linked list

class List
{
    public:
        //Konstruktor
        List();
        //Destruktor
        ~List();
        //initiering av lista
        List(std::initializer_list<int> const list);
        //Kopieringskonstruktor
        List(List const& other);
        //Kopieringstilldelningsoperator
        List &operator=(List const & other);
        //Flyttkonstruktor
        List(List && other);
        //Flyttilldelningsoperator
        List &operator=(List && other);
        //Create sentinel
        void create_sentinel();
        //Insert
        void insert(int const value);
        //Delete object
        void delete_object(int i);
        //find node with index
        Node* find_node(int const i) const;

        //room for more functions
        std::string print_list();




 
    private:

        struct Node
        {
            int value{};
            Node* next;
            Node* prev;
        };

    Node* head{nullptr};
    Node* tail{nullptr};
    void insert_before(int const value, Node* current);
};

#endif