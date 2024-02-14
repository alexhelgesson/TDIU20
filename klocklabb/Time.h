#ifndef TIME_H
#define TIME_H
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>


class Time {
    public:

        //Functions
        Time();
        Time(int hour, int minute, int second);
        Time(std::string const& string_time);
        std::string to_string() const;
        std::string to_string(bool is_twelve_hour_format) const;
        int get_hour() const;
        int get_minute() const;
        int get_second() const;
        bool is_am() const;
        void format();
        
        //Operators
        Time& operator++();
        Time operator++(int);
        Time& operator--();
        Time operator--(int);
        bool operator==(Time const& rhs) const;
        bool operator!=(Time const& rhs) const;
        bool operator<(Time const& rhs) const;
        bool operator<=(Time const& rhs) const;
        bool operator>(Time const& rhs) const;
        bool operator>=(Time const& rhs) const;
        

        //Bonus
        Time& operator+=(int);
        Time& operator-=(int);
        
    private:
        int hour;
        int minute;
        int second;      
};

std::ostream& operator<<(std::ostream& os, Time const& rhs);
std::istream& operator>>(std::istream& is, Time &t);

#endif