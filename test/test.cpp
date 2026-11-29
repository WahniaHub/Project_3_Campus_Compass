#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include "CampusCompass.h"

using namespace std;


TEST_CASE("Example Test Name - Change me!", "default") {
  int one = 1;

  REQUIRE(one == 1); // fix me!

  REQUIRE(true); // also fix me!
}

TEST_CASE("Test 2", "section") {
  int one = 1;

  SECTION("num is 2") {
    int num = one + 1;
    REQUIRE(num == 2);
  };

  SECTION("num is 3") {
    int num = one + 2;
    REQUIRE(num == 3);
  };


}


TEST_CASE("Example CampusCompass Output Test", "Given_Test") {
  // the following is a "raw string" - you can write the exact input (without
  //   any indentation!) and it should work as expected
  // this is based on the input and output of the first public test case
  string input = R"(6
insert "Student A" 10000001 1 1 COP3502
insert "Student B" 10000002 1 1 COP3502
insert "Student C" 10000003 1 2 COP3502 MAC2311
dropClass 10000001 COP3502
remove 10000001
removeClass COP3502
)";

  string expectedOutput = R"(successful
successful
successful
successful
unsuccessful
2
)";

  string actualOutput;

  // somehow pass your input into your CampusCompass and parse it to call the
  // correct functions, for example:
  /*
  CampusCompass c;
  c.parseInput(input)
  // this would be some function that sends the output from your class into a string for use in testing
  actualOutput = c.getStringRepresentation()
  */

  REQUIRE(actualOutput == expectedOutput);
}
