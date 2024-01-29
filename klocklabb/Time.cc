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


int Time::get_hour()
{
    return hour;
}

int Time::get_minute()
{
    return minute;
}

int Time::get_second()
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
