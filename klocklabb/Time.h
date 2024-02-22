#ifndef TIME_H
#define TIME_H
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#define CATCH_CONFIG_MAIN
#include "catch.hpp"


class Time {
    public:

        //Functions
        Time() = default;
        Time(int hour, int minute, int second);
        Time(std::string const& string_time);
        std::string to_string(bool is_twelve_hour_format = false) const;
        int get_hour() const;
        int get_minute() const;
        int get_second() const;
        bool is_am() const;
        void format();
        int to_seconds() const;
        
        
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

        std::string time_string_format(bool is_twelve_hour_format) const;
        void validate_time() const;
};

std::ostream& operator<<(std::ostream& os, Time const& rhs);
std::istream& operator>>(std::istream& is, Time &t);

#endif