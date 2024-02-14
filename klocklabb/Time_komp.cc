#include <iostream>
#include <iomanip>
#include <string>
#include "Time.h"
#include <stdexcept>
#include <sstream>

// Komplettering: Kodupprepning i rimlighetskontroll av indata i konstruktorn.
// Komplettering: Alla datamedlemmar ska initieras i datamedlemsinitieringslistan.
// Komplettering: stoi kastar ett eget undantag som inte ska läcka vidare till er användare.
// Komplettering: Upprepa inte strömmanipulatorer som gäller tills vidare.
// Komplettering: Kodupprepning i to_string.
// Komplettering: Kodupprepning i jämförelseoperatorerna.
// Komplettering: operator<< har inte korrekt format.
// Komplettering: formatera koden konsekvent.

// Kommentar/Tips: Om det enda som returneras i en if-sats
// är true och else false kan man returnera villkoret direkt.
// Ex:
// if (x == 10)
//     return true;
// else
//     return false;
//
// Kan skrivas som endast:
// return x == 10;

Time::Time()
:hour{0}, minute{0}, second{0}
{
}
Time::Time(int hour, int minute, int second)
:hour{hour}, minute{minute}, second{second}
{
    if (hour > 23)
    {
        throw std::logic_error("Hour can not be above 23");
    }

    if (minute > 59)
    {
        throw std::logic_error("Minute can not be above 59");
    }

    if (second > 59)
    {
        throw std::logic_error("Second can not be above 59");
    }
    
}

Time::Time(std::string string_time)
{
    
    hour = stoi(string_time.substr(0,2));
    minute = stoi(string_time.substr(3,2));
    second = stoi(string_time.substr(6,2));

    if (hour > 23)
    {
        throw std::logic_error("Hour can not be above 23");
    }

    if (minute > 59)
    {
        throw std::logic_error("Minute can not be above 59");
    }

    if (second > 59)
    {
        throw std::logic_error("Second can not be above 59");
    }
}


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


bool Time::is_am()
{
    if (hour < 12)
    {
        return true;
    }
    else
    {
        return false;
    }
}


std:: string Time::to_string()
{     
    std::ostringstream oss{};
    oss << std::setw(2) << std::setfill('0') << hour << ':' 
    << std::setw(2) << std::setfill('0') << minute << ':' 
    << std::setw(2) << std::setfill('0') << second;
    return oss.str();   
}

std:: string Time::to_string(bool is_twelve_hour_format)
{
    if(!is_twelve_hour_format)
    {
        return to_string();
    }
    else
    {      
        int display_hour = hour;
        std::string am_pm = "am";

        if (display_hour == 12)
        {
            display_hour = 0;
            am_pm = "pm";
        }
        else if (display_hour > 12)
        {
            display_hour = display_hour - 12;
            am_pm = "pm";
        }

        std::ostringstream oss{};
        oss << std::setw(2) << std::setfill('0') << display_hour << ':' 
        << std::setw(2) << std::setfill('0') << minute << ':' 
        << std::setw(2) << std::setfill('0') << second << " " << am_pm;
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
       if (hour < rhs.hour)
       {
            return true;
       }
       else if (hour == rhs.hour)
       {
           if (minute < rhs.minute)
           {
                return true;
           }
           else if (minute == rhs.minute)
           {
                if (second < rhs.second)
                {
                    return true;
                }
                else
                {
                    return false;
                }
           }
        }
        return false;
    }


    bool Time::operator<= (Time const& rhs) const
    {
        return !(*this > rhs);
    }

    bool Time::operator>(Time const& rhs) const
     {
        if (hour > rhs.hour)
        {
            return true;
        }
        else if (hour == rhs.hour)
        {
            if (minute > rhs.minute)
            {
                return true;
            }
            else if (minute == rhs.minute)
            {
                if (second > rhs.second)
                {
                    return true;
                }
                else
                {
                    return false;
                }
            }
        }
        return false;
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

    std::ostream& operator<<(std::ostream& oss, Time const& rhs)
    {
        oss << rhs.get_hour() << ":" << rhs.get_minute() << ":" << rhs.get_second();
        return oss; 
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

    std::istream& operator>>(std::istream& is, Time& t)
    {
        char c;
        is >> t.hour >> c >> t.minute >> c >> t.second;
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
