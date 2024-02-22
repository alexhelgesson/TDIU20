#include <iostream>
#include <iomanip>
#include <string>
#include "Time.h"
#include <stdexcept>
#include <sstream>



Time::Time(int hour, int minute, int second)
:hour{hour}, minute{minute}, second{second}
{   
    validate_time();
}
//time to string 
Time::Time(std::string const& string_time)
    :hour{}, minute{}, second{}
{  
    std::istringstream iss{string_time};
    char c;
    iss >> hour >> c >> minute >> c >> second;
    validate_time();
}

//getters
int Time::get_hour() const
{   
    return hour;
}


int Time::get_minute() const
{
    return minute;
}


int Time::get_second() const
{
    return second;
}


bool Time::is_am() const
{
    return hour < 13;
}


//Transform time to string
std:: string Time::to_string(bool is_twelve_hour_format) const
{
   return time_string_format(is_twelve_hour_format);
}

//Format for output
std::string Time::time_string_format(bool is_twelve_hour_format) const
   {    
        int display_hour{hour};
        std::string am_pm{};
        std::ostringstream oss{};
       
       if(is_twelve_hour_format)
       {
           if(hour == 0)
           {
                display_hour = 12;
                am_pm = " am";
           }
           else if(hour > 12)
           {
                display_hour = hour - 12;
                am_pm = " pm";
           }
           else if(hour == 12)
           {
                am_pm = " pm";
           }
           else
           {
                am_pm = " am";
           }

       }

        oss << std::setw(2) << std::setfill('0') << display_hour << ':' 
        << std::setw(2) << std::setfill('0') << minute << ':' 
        << std::setw(2) << std::setfill('0') << second << am_pm;
        return oss.str();
   }


//OPERATORS

    //postincrement
    Time& Time::operator++()
    {   
        second++;
        format();
        return *this;
    }

    //preincrement
    Time Time::operator++(int)
    {   
        Time tmp{*this};
        ++(*this);
        return tmp;
    }

    //postdecrement
    Time& Time::operator--()
    {   
        second--;
        format();
        return *this;
    }
    //predecrement
    Time Time::operator--(int)
    {   
        Time tmp{*this};
        --(*this);
        return tmp;
    }

    //Convert to seconds to compare
    int Time::to_seconds() const
    {
        return hour * 3600 + minute * 60 + second;
    }


    bool Time::operator<(const Time& rhs) const 
    {
        return this->to_seconds() < rhs.to_seconds();
    }


    bool Time::operator==(const Time& rhs) const
    {
        return this->to_seconds() == rhs.to_seconds();
    }

    bool Time::operator!=(const Time& rhs) const 
    {
        return !(*this == rhs);
    }


    bool Time::operator>(const Time& rhs) const 
    {
        return rhs < *this;
    }


    bool Time::operator<=(const Time& rhs) const 
    {
        return !(*this > rhs);
    }


    bool Time::operator>=(const Time& rhs) const 
    {
        return !(*this < rhs);
    }


    std::ostream& operator<<(std::ostream& os, Time const& rhs)
    {
        os << rhs.to_string();
        return os; 
    }

    //Bonusuppgift
    Time& Time::operator+=(int add)
    {
        second += add;
        format();
        return *this;
    }


    Time& Time::operator-=(int sub)
    {
        second -= sub;
        format();
        return *this;
    }


    std::istream& operator>>(std::istream& is, Time &t)
    {   
        int hour1{};
        int minute1{};
        int second1{};
        char c;
        is >> hour1 >> c >> minute1 >> c >> second1;
        t = Time(hour1, minute1, second1);
        return is;
    }

    //Format
    void  Time::format()
    {
        if (second >= 60)
        {   
            second -= 60;
            minute ++;
        }
        else if (second < 0)
        {
            second += 60;
            minute --;
        }

        if (minute >= 60)
        {   
            minute -= 60; 
            hour ++;
        }
        else if (minute < 0)
        {
            minute += 60;
            hour --;
        }

        if (hour >= 24)
        {
            hour -= 24;
        }
        else if (hour < 0)
        {
            hour += 24;
        }
    }


    void Time::validate_time() const
    {
        if (hour < 0 || hour >= 24 || minute < 0 || minute >= 60 || second < 0 || second >= 60)
        {
            throw std::invalid_argument("Invalid time");
        }
    }


   
