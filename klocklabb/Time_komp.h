#ifndef TIME_H
#define TIME_H
#include <string>

// Information om komplettering:
//   Siffrorna hänvisar till rättningsprotokollet som finns på
//   kurshemsidan -> läsning -> Literatur -> "Uppgruppens bedömningsprotokoll"
//   Kompletteringen kan gälla hela filen och alla filer i labben,
//   så får ni komplettering på en sak, kan samma sak förekomma på
//   fler ställen utan att jag skrivit det.
//
//   Komplettering lämnas in via sendlab efter senast en (1) vecka
//
//   Har ni frågor om kompletteringen kan ni maila mig på:
//   eric.ekstrom@liu.se

// Komplettering: Ett klockslag anses bestå av tre
//   variabler HH, MM och SS. Att spara en ytterligare
//   representation behövs inte Om det behövs en annan
//   representation kan vi ha en funktion som konverterar
//   till denna vid behov.

// Komplettering: Kompilerar med varningar.
// Komplettering: Inkludera alla bibliotek ni använder.
// Komplettering: 'friend' är inte tillåtet.
// Komplettering: Parameteröverföring av sammansatta datatyper ska ske som konstant referens.
// Komplettering: Operatorer och funktioner som inte ändrar på objektets tillstånd ska markeras som konstanta.


class Time {
    public:

        //Functions
        Time();
        Time(int hour, int minute, int second);
        Time(std::string string_time);
        std::string to_string();
        std::string to_string(bool is_twelve_hour_format);
        int get_hour() const;
        int get_minute() const;
        int get_second() const;
        bool is_am();
        void format();

        //stringstreams
        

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
        friend std::ostream& operator<<(std::ostream& oss, Time const& rhs);

        //Bonus
        Time& operator+=(int);
        Time& operator-=(int);
        friend std::istream& operator>>(std::istream& iss, Time& t);
        

    private:
        int hour;
        int minute;
        int second;
        std::string string_time;
        
};

#endif
