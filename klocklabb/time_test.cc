#include "catch.hpp"
#include "Time.h"
#include <sstream>



using namespace std;

TEST_CASE ("Constructors and getters")
{
   SECTION("Default")
   {
      Time empty{};
     CHECK( empty.get_hour()   == 0 );
     CHECK( empty.get_minute() == 0 );
     CHECK( empty.get_second() == 0 );
   }


   SECTION("Integer")
   {
      Time t0{0,0,0};
      Time t1{12,30,30};
      Time t2{23,59,59};

      CHECK_THROWS( Time{13,35,60} );
      CHECK_THROWS( Time{13,60,35} );
      CHECK_THROWS( Time{24,35,35} );
             
      CHECK( t0.get_hour()   == 0 );
      CHECK( t0.get_minute() == 0 );
      CHECK( t0.get_second() == 0 );
      CHECK( t1.get_hour()   == 12 );
      CHECK( t1.get_minute() == 30 );
      CHECK( t1.get_second() == 30 );
      CHECK( t2.get_hour()   == 23 );
      CHECK( t2.get_minute() == 59 );
      CHECK( t2.get_second() == 59 );
   }



   SECTION("String")
   {
      Time t0{"00:00:00"};
      Time t1{"12:30:30"};
      Time t2{"23:59:59"};

      CHECK_THROWS( Time{"13:35:60"} );
      CHECK_THROWS( Time{"13:60:35"} );
      CHECK_THROWS( Time{"24:35:35"} );

      CHECK( t0.get_hour()   == 0 );
      CHECK( t0.get_minute() == 0 );
      CHECK( t0.get_second() == 0 );
      CHECK( t1.get_hour()   == 12 );
      CHECK( t1.get_minute() == 30 );
      CHECK( t1.get_second() == 30 );
      CHECK( t2.get_hour()   == 23 );
      CHECK( t2.get_minute() == 59 );
      CHECK( t2.get_second() == 59 );  
   }

}

TEST_CASE ("is_am") 
{
   Time t0{"05:00:00"};
   Time t1{"14:00:00"};
   Time t2("12:00:00");
   Time t3{"11:59:59"};
   Time t4{"00:00:00"};
   Time t5{"23:59:59"};

   CHECK_THROWS( Time{"13:35:60"} );
   CHECK_THROWS( Time{"13:60:35"} );
   CHECK_THROWS( Time{"24:35:35"} );

   CHECK       (t0.is_am() == true);
   CHECK_FALSE (t1.is_am() == true);
   CHECK       (t2.is_am() == true);
   CHECK       (t3.is_am() == true);
   CHECK       (t4.is_am() == true);
   CHECK_FALSE (t5.is_am() == true);
}


TEST_CASE ("to_string")
{
   Time t0{};
   Time t1{11, 59, 59};
   Time t2{12, 0, 0};
   Time t3{13, 0, 0};
   Time t4{23, 59, 59};

   SECTION("24 hour format no argument")
   {  
     
      CHECK(t0.to_string() == "00:00:00");
      CHECK(t1.to_string() == "11:59:59");
      CHECK(t2.to_string() == "12:00:00");
      CHECK(t3.to_string() == "13:00:00");
      CHECK(t4.to_string() == "23:59:59");
   }
   
   SECTION("24 hour format with argument")
   {  
      
      CHECK(t0.to_string(false) == "00:00:00");
      CHECK(t1.to_string(false) == "11:59:59");
      CHECK(t2.to_string(false) == "12:00:00");
      CHECK(t3.to_string(false) == "13:00:00");
      CHECK(t4.to_string(false) == "23:59:59");  
   }

   SECTION("12 hour format")
   {

      CHECK(t0.to_string(true) == "12:00:00 am");
      CHECK(t1.to_string(true) == "11:59:59 am");
      CHECK(t2.to_string(true) == "12:00:00 pm");
      CHECK(t3.to_string(true) == "01:00:00 pm");
      CHECK(t4.to_string(true) == "11:59:59 pm"); 
   }
}


TEST_CASE("to_string for 12-hour format Special Cases") 
{
   Time midnight("00:00:00");
   Time noon("12:00:00");

   CHECK(midnight.to_string(true) == "12:00:00 am");
   CHECK(noon.to_string(true) == "12:00:00 pm");
}

TEST_CASE ("Operators")
{
   Time t0{};
   Time t1{11, 59, 59};
   Time t2{12, 0, 0};
   Time t3{13, 0, 0};
   Time t4{23, 59, 59};

   SECTION("==")
   {
      CHECK((t0 == t0) == true);
      CHECK((t1 == t2) == false);
      CHECK((t2 == t2) == true);
      CHECK((t3 == t4) == false);
      CHECK((t4 == t4) == true);
   }

   SECTION("Preinkrement")
   {
      CHECK(++t0 == Time{0,0,1});
      CHECK(++t1 == Time{12,0,0});
      CHECK(++t2 == Time{12,0,1});
      CHECK(++t3 == Time{13,0,1});
      CHECK(++t4 == Time{0,0,0});
   }

   SECTION("Postinkrement")
   {
      CHECK(t0++ == Time{0,0,0});
      CHECK(t1++ == Time{11,59,59});
      CHECK(t2++ == Time{12,0,0});
      CHECK(t3++ == Time{13,0,0});
      CHECK(t4++ == Time{23,59,59});
   }

   SECTION("Predekrement")
   {
      CHECK(--t0 == Time{23,59,59});
      CHECK(--t1 == Time{11,59,58});
      CHECK(--t2 == Time{11,59,59});
      CHECK(--t3 == Time{12,59,59});
      CHECK(--t4 == Time{23,59,58});
   }

   SECTION("Postdekrement")
   {
      CHECK(t0-- == Time{0,0,0});
      CHECK(t1-- == Time{11,59,59});
      CHECK(t2-- == Time{12,0,0});
      CHECK(t3-- == Time{13,0,0});
      CHECK(t4-- == Time{23,59,59});
   }

   SECTION("<")
   {
      CHECK((t0 < t1) == true);
      CHECK((t1 < t2) == true);
      CHECK((t3 < t2) == false);
      CHECK((t3 < t4) == true);
      CHECK((t4 < t0) == false);
   }

   SECTION(">")
   {
      CHECK((t1 > t0) == true);
      CHECK((t1 > t2) == false);
      CHECK((t3 > t2) == true);
      CHECK((t3 > t4) == false);
      CHECK((t4 > t0) == true);
   }

   SECTION("<=")
   {
      CHECK((t0 <= t1) == true);
      CHECK((t2 <= t1) == false);
      CHECK((t2 <= t3) == true);
      CHECK((t3 <= t4) == true);
      CHECK((t4 <= t0) == false);
   }

   SECTION(">=")
   {
      CHECK((t1 >= t0) == true);
      CHECK((t1 >= t2) == false);
      CHECK((t3 >= t2) == true);
      CHECK((t3 >= t4) == false);
      CHECK((t4 >= t0) == true);
   }

   SECTION("!=")
   {
      CHECK((t0 != t1) == true);
      CHECK((t2 != t2) == false);
      CHECK((t2 != t3) == true);
      CHECK((t4 != t4) == false);
      CHECK((t4 != t0) == true);
   }
}


TEST_CASE("Bonusuppgift")
{
   Time t0{};
   Time t1{11, 59, 59};
   Time t2{12, 0, 0};
   Time t3{13, 0, 0};
   Time t4{23, 59, 59};
   

   SECTION("+=")
   {
      t0 += 1;
      CHECK(t0.to_string() == "00:00:01");
      t0 += -1;
      CHECK(t0.to_string() == "00:00:00");
      t1 += 1;
      CHECK(t1.to_string() == "12:00:00");
      t1 += -1;
      CHECK(t1.to_string() == "11:59:59");
      t2 += 1;
      CHECK(t2.to_string() == "12:00:01");
      t2 += -1;
      CHECK(t2.to_string() == "12:00:00");
      t3 += 1;
      CHECK(t3.to_string() == "13:00:01");
      t3 += -1;
      CHECK(t3.to_string() == "13:00:00");
      t4 += 1;
      CHECK(t4.to_string() == "00:00:00");
      t4 += -1;
      CHECK(t4.to_string() == "23:59:59");
   }

   SECTION("-=")
   {
     t0 -= 1;
      CHECK(t0.to_string() == "23:59:59");
      t0 -= -1;
      CHECK(t0.to_string() == "00:00:00");
      t1 -= 1;
      CHECK(t1.to_string() == "11:59:58");
      t1 -= -1;
      CHECK(t1.to_string() == "11:59:59");
      t2 -= 1;
      CHECK(t2.to_string() == "11:59:59");
      t2 -= -1;
      CHECK(t2.to_string() == "12:00:00");
      t3 -= 1;
      CHECK(t3.to_string() == "12:59:59");
      t3 -= -1;
      CHECK(t3.to_string() == "13:00:00");
      t4 -= 1;
      CHECK(t4.to_string() == "23:59:58");
      t4 -= -1;
      CHECK(t4.to_string() == "23:59:59");
   }
}

TEST_CASE("Istream")
{   
   Time t;
   std::istringstream iss{"12:30:30"};
   iss >> t;

   CHECK(t.get_hour()   == 12);
   CHECK(t.get_minute() == 30);
   CHECK(t.get_second() == 30);
}

TEST_CASE("Ostream")
{
   Time t0{};
   Time t1{11, 59, 59};
   Time t2{12, 0, 0};
   Time t3{13, 0, 0};
   Time t4{23, 59, 59};

   std::ostringstream oss{};
   oss << t0;
   CHECK(oss.str() == "00:00:00");
   oss.str("");

   oss << t1;
   CHECK(oss.str() == "11:59:59");
   oss.str("");

   oss << t2;
   CHECK(oss.str() == "12:00:00");
   oss.str("");

   oss << t3;
   CHECK(oss.str() == "13:00:00");
   oss.str("");

   oss << t4;
   CHECK(oss.str() == "23:59:59");
   oss.str("");
}




