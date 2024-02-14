#include <iostream>
#include <iomanip>
#include <string>
#include "Time.h"
#include <stdexcept>
#include <sstream>



Time::Time()
:hour{0}, minute{0}, second{0}
{
}

Time::Time(int hour, int minute, int second)
:hour{hour}, minute{minute}, second{second}
{
    if (hour >= 24 or minute > 59 or second > 59)
    {
        throw std::logic_error("Invalid time");
    }    
}
//time to string 
Time::Time(std::string const& string_time)
{  
    std::istringstream iss{string_time};
    char c;
    iss >> hour >> c >> minute >> c >> second;

    if (hour >= 24 or minute > 59 or second > 59)
    {
        throw std::logic_error("Invalid time");
    }    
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
    return hour < 12;
}

//transform time to string
std:: string Time::to_string() const
{     
    std::ostringstream oss{};
    oss << std::setw(2) << std::setfill('0') << hour << ':' 
    << std::setw(2) << minute << ':' 
    << std::setw(2) << second;
    return oss.str();   
}

std:: string Time::to_string(bool is_twelve_hour_format) const
{
    int display_hour = hour;
    std::string am_pm = "am";

    
    if(!is_twelve_hour_format)
    {
        return to_string();
    }
    else
    {      
        if (hour == 0)
        {
            display_hour = 12;
            am_pm = "am";
        }
        else if (display_hour > 12)
        {
            display_hour -= 12;
            am_pm = "pm";
        }
        else if(display_hour == 12)
        {
            am_pm = "pm";
        }
        
        std::ostringstream oss{};
        oss << std::setw(2) << std::setfill('0') << display_hour << ':' 
        << std::setw(2) << minute << ':' 
        << std::setw(2) << second 
        << " " << am_pm;
        return oss.str();  
    } 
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

    bool Time::operator<(Time const& rhs) const
    {
       return hour < rhs.hour ||
           (hour == rhs.hour && minute < rhs.minute) ||
           (hour == rhs.hour && minute == rhs.minute && second < rhs.second);
    }

    bool Time::operator>(Time const& rhs) const
    {
        return hour > rhs.hour || 
            (hour == rhs.hour && minute > rhs.minute) ||
            (hour == rhs.hour && minute == rhs.minute && second < rhs.second);
    }

    bool Time::operator<= (Time const& rhs) const
    {
        return !(*this > rhs);
    }

    bool Time::operator>=(Time const& rhs) const
    {
       return !(*this < rhs);
    }


    bool Time::operator==(Time const& rhs) const
    {   
        return hour == rhs.hour && minute == rhs.minute && second == rhs.second;
    }

    bool Time::operator!=(Time const& rhs) const
    {
        return not (*this == rhs);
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
