//börja med det mest generella och ta detljerna senare


#include "deck.h"
#include <iostream>

//exempel-huvudprogram
int main()
{
    Deck deck1{};
    deck1.shuffle();
    while(! deck1.is_empty())
    {   
        deck1[1];

        Card card1 {deck1.draw()};
        Card card2 {deck1.draw()};

        if (card1 < card2)
        {
            std::cout << "du förlorade!" << std::endl;
        }
        
        std::cout << card1 << card2 << std::endl;
        ++card1;
        card1++;
    }
}

//header-fil för Deck
#ifndef DECK_H
#define DECK_H
#include "card.h"
#include <vector>

class Deck
{
public:
    Deck();
    void shuffle();
    bool is_empty() const;
    Card draw();

   Card operator[](int index)const;
private:
    std::vector<Card>cards;
};

#endif


//header-fil Card
#ifndef CARD_H
#define CARD_H
#include <String>

class Card
{
public:
    Card(std::string const& in_suit, int in_value);

   std::string to_string();ß
   int get_value() const;

   bool operator <(Card const& rhs) const;
   bool operator <(Card const& rhs) const;

   Card& operator++();
   Card& operator++(int);

private:
    int value;
    std::string suit;

};
std::ostream& operator <<(std::ostream& os, Card const& rhs);

#endif


//implementeringsfil Card
#include "card.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

Card:Card(std::string const& in_suit, int in_value)
    :value{in_value}, suit{in_suit}
{
    if ( value <= 0 or value > 13)
    {
        throw std::out_of_range{"måste vara inom 1,13"};
    }
}


std::string Card::to_string()
{  
    std:ostringstream oss{};
    oss << std::setw(10)<< suit << " " << value;
    return oss.str();
}

int Card::get_value() const
{
    return value;
}


bool Card::operator <(Card const& rhs) const
{
  return value < rhs.value;
}

bool Card::operator >(Card const& rhs) const
{
  return rhs < *this;
}

std::ostream& operator <<(std::ostream& os, Card const& rhs)
{
    os << rhs.to_string();
    return os; 
}

Card& Card::operator++();
{
    value++;
    return *this;
}

Card Card::operator++(int);
{
    card tmp{*this};
    ++(*this);
    return tmp;
}






//Implementeringsfil Deck
#include "deck.h"

Deck::Deck()
    :cards{}
{
        for(inr i{};i <= 13;i++)
        {
            cards.push_back(Card{"hearts", i});
            cards.push_back(Card{"clubs", i});
            cards.push_back(Card{"diamonds", i});
            cards.push_back(Card{"spades", i});
            
        }
}

void Deck::sfuffle()
{
    //lämnas som övning till läsaren
}

bool Deck::is_empty()const
{
    return cards.empty();
}

Card Deck::draw()
{
    Card tmp {cards.back()};
    cards.pop_front();
    return tmp;
}

Card Deck::operator[](int index)const;
{
   return cards.at(index);
}

// Testdriven utveckling (TDD)

// 1. Skriv ett test
// 2. Kompilera och se att det inte kompilerar
// 3. Skriv mini