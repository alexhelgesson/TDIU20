#ifndef TIME_H
#define TIME_H
#include <string>

class Time {
    public:
        Time();
        Time(int hour, int minute, int second);
        Time(std::string string_time);
        std::string to_string();
        std::string to_string(bool is_twelve_hour_format);
        int get_hour();
        int get_minute();
        int get_second();
        bool is_am();
    private:
        int hour;
        int minute;
        int second;
        std::string string_time;
        
};

#endif