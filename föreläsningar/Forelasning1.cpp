#include iostream
#include string
#include vector 
#include iomanip 


using namespace std;



//imperativt
struct Vector
{
    int x;
    int y;
};



//onjektorienterad
class Vector
{
    public:
    int x;
    int y;

    int length() const
    {
        return sqrt(x * x + y * y);
    }
};




int main()
{

Vector V1 {3, 4};
Vector V2 {7, 2};


cout << v1.x << endl;
cout << v2.y << endl; 




return 0; 
}

//variabler
private:
int x;
int y;
//går ej att ändra variabler eller skriva ut



//objekt


//Klass
class A
{
    public:
    int x; char y;
    void foo();
};

//konstruktor
vector(int init_x, int init_y)

: x {init_x}, y {init_y} //datamedlemsinitieringslista
{
    //funktionsblock
}

//flera konstruktorer
Vector();
Vector(int x, int y);

//defalt-konstruktor
Vector() = default; 


//filuppdelning
//klasser deklareras i header-fil ".h"
