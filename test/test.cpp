// #include <catch2/catch_test_macros.hpp>
// #include <iostream>
// #include <sstream>
// #include <string>
// #include "CampusCompass.h"

// using namespace std;

// // Helper function to run input commands and capture output
// static void loadFiles(CampusCompass &compass, const string &edgesFile, const string &classesFile) {
//     REQUIRE(compass.ParseCSV(edgesFile, classesFile));
// }

// static string runCommands(CampusCompass &compass, const string &commands) {
//     ostringstream out;
//     streambuf *coutBuf = cout.rdbuf(out.rdbuf()); // Redirect cout to out
//     compass.ParseCommand(commands);
//     cout.rdbuf(coutBuf); // Restore cout

//     string s = out.str();
//     while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) {
//         s.pop_back(); // Remove trailing newline or carriage return
//     }
//     return s;
// }



// //Tests for Incorrect Commands Formats

// TEST_CASE("Incorrect Commands Rejections", "[invalidity]") {
//     CampusCompass compass;
//     loadFiles(compass, "data/edges.csv", "data/classes.csv");

//     //digit is in the name
//     REQUIRE(runCommands(compass, "insert \"A11y\" 45679999 1 1 COP3530") == "unsuccessful");
//     //ID is too short
//     REQUIRE(runCommands(compass, "insert \"Alice\" 4567999 1 1 COP3530") == "unsuccessful");
//     //ID is too long
//     REQUIRE(runCommands(compass, "insert \"Alice\" 456799999 1 1 COP3530") == "unsuccessful");
//     //N stated to by 2 but only 1 is given
//     REQUIRE(runCommands(compass, "insert \"Alice\" 45679999 1 2 COP3530") == "unsuccessful"); 
//     //class code does not exist
//     REQUIRE(runCommands(compass, "insert \"Alice\" 45679999 1 1 ZZZ3530") == "unsuccessful");
//     //name is missing quotes
//     REQUIRE(runCommands(compass, "insert Alice 45679999 1 1 COP3530") == "unsuccessful");
//     //mispelled command
//     REQUIRE(runCommands(compass, "inser \"Alice\" 45679999 1 1 COP3530") == "unsuccessful");
//     //wrong capitlization of command
//     REQUIRE(runCommands(compass, "Insert \"Alice\" 45679999 1 1 COP3530") == "unsuccessful");
//     //class code is in the wrong format
//     REQUIRE(runCommands(compass, "insert \"Alice\" 45679999 1 1 COP35") == "unsuccessful");
//     //class code is in the wrong format
//     REQUIRE(runCommands(compass, "insert \"Alice\" 45679999 1 1 COP35300") == "unsuccessful");
//     //failed insertion results in no students being created 
//     REQUIRE(runCommands(compass, "remove 45679999") == "unsuccessful");  
// }


// //Special Edge Cases

// TEST_CASE("Special Edge Cases", "[edge of edge cases]") {
//     CampusCompass compass;
//     loadFiles(compass, "data/edges.csv", "data/classes.csv");

//     SECTION("removing a student that does not exist") {
//       REQUIRE(runCommands(compass, "remove 12345678") == "unsuccessful");
//     }

//     SECTION("duplicate ID") {
//       REQUIRE(runCommands(compass, "insert \"Alice\" 45679999 1 1 COP3530") == "successful");
//       REQUIRE(runCommands(compass, "insert \"Bob\" 45679999 2 1 COP3530") == "unsuccessful");
//     }

//     SECTION("dropping a class the student is not enrolled in") {
//       REQUIRE(runCommands(compass, "insert \"Alice\" 45679999 1 1 COP3530") == "successful");
//       REQUIRE(runCommands(compass, "drop 45679999 COP3531") == "unsuccessful");
//     }
    
//     SECTION("replacing a class with a class that the student is already in (keeping both classes therefore)"){
//       REQUIRE(runCommands(compass, "insert \"Alice\" 45679999 1 2 COP3530 MAC2311") == "successful");
//       REQUIRE(runCommands(compass, "replaceClass 45679999 COP3530 MAC2311") == "unsuccessful");
//       REQUIRE(runCommands(compass, "printShortestEdges 45679999") == "Time For Shortest Edges: Alice\nCOP3530: 23\nMAC2311: 18");
//     }

//     SECTION("removing a class that nobody is enrolled in") {
//       REQUIRE((runCommands(compass, "removeClass EEL4744") == "unsuccessful"));
//     }

//     SECTION("dropping a class that results in the student having no classes left") {
//       REQUIRE(runCommands(compass, "insert \"Alice\" 45679999 1 1 COP3530") == "successful");
//       REQUIRE(runCommands(compass, "dropClass 45679999 COP3530") == "successful");
//       REQUIRE(runCommands(compass, "remove 45679999") == "unsuccessful"); // Student should have been removed automatically
//     }

//     SECTION("edge status for an edge that does not exist") {
//       REQUIRE(runCommands(compass, "checkEdgeStatus 1 100") == "DNE");
//     }
//   }

//   //testing out the success of commands that are valid and should be successful

//   TEST_CASE("Successful Commands", "[validity]") {
//     CampusCompass compass;
//     loadFiles(compass, "data/edges.csv", "data/classes.csv");

//     REQUIRE(runCommands(compass, "insert \"Alice\" 11111111 1 2 COP3530 CDA3101") == "successful");
//     REQUIRE(runCommands(compass, "insert \"Bob\" 22222222 1 1 COP3530") == "successful");
//     REQUIRE(runCommands(compass, "insert \"Charlie\" 33333333 1 2 COP3530 MAC2311") == "successful");

//     // dropClass: Alice keeps only CDA3101
//     REQUIRE(runCommands(compass, "dropClass 11111111 COP3530") == "successful");
//     REQUIRE(runCommands(compass, "dropClass 11111111 COP3530") == "unsuccessful");
//     REQUIRE(runCommands(compass, "printShortestEdges 11111111") ==
//             "Time For Shortest Edges: Alice\nCDA3101: 23");

//     // replaceClass: Alice CDA3101 -> EEL3701, Charlie MAC2311 -> EEL3701
//     REQUIRE(runCommands(compass, "replaceClass 11111111 CDA3101 EEL3701") == "successful");
//     REQUIRE(runCommands(compass, "replaceClass 33333333 MAC2311 EEL3701") == "successful");
//     REQUIRE(runCommands(compass, "replaceClass 33333333 MAC2311 CDA3101") == "unsuccessful"); // Charlie no longer has MAC2311
//     REQUIRE(runCommands(compass, "printShortestEdges 11111111") ==
//             "Time For Shortest Edges: Alice\nEEL3701: 19");

//     // removeClass: COP3530 is held by Bob and Charlie; Bob loses his only class and is removed
//     REQUIRE(runCommands(compass, "removeClass COP3530") == "2");
//     REQUIRE(runCommands(compass, "removeClass COP3530") == "unsuccessful");
//     REQUIRE(runCommands(compass, "remove 22222222") == "unsuccessful");   // already gone
//     REQUIRE(runCommands(compass, "printShortestEdges 33333333") ==
//             "Time For Shortest Edges: Charlie\nEEL3701: 19");

//     // remove
//     REQUIRE(runCommands(compass, "remove 33333333") == "successful");
//     REQUIRE(runCommands(compass, "remove 33333333") == "unsuccessful");
//     REQUIRE(runCommands(compass, "remove 11111111") == "successful");
//     REQUIRE(runCommands(compass, "removeClass EEL3701") == "unsuccessful"); // exists, nobody left in it
// }

// // shortest edge test case

// TEST_CASE("Shortest Edge Test Case", "[shortestEdge]") {
//     CampusCompass compass;
//     loadFiles(compass, "data/edges.csv", "data/classes.csv");

//     REQUIRE(runCommands(compass, "insert \"Dana Test\" 55555555 1 2 EEL3701 PHY2048") == "successful");

//     // both reachable: 1 -> 49 is 19, and 49 -> 56 adds 1
//     REQUIRE(runCommands(compass, "printShortestEdges 55555555") ==
//             "Time For Shortest Edges: Dana Test\nEEL3701: 19\nPHY2048: 20");

//     // close the only edge into location 56
//     REQUIRE(runCommands(compass, "checkEdgeStatus 49 56") == "open");
//     REQUIRE(runCommands(compass, "toggleEdgesClosure 1 49 56") == "successful");
//     REQUIRE(runCommands(compass, "checkEdgeStatus 49 56") == "closed");
//     REQUIRE(runCommands(compass, "isConnected 1 56") == "unsuccessful");
//     REQUIRE(runCommands(compass, "printShortestEdges 55555555") ==
//             "Time For Shortest Edges: Dana Test\nEEL3701: 19\nPHY2048: -1");

//     // reopen it: reachable again
//     REQUIRE(runCommands(compass, "toggleEdgesClosure 1 49 56") == "successful");
//     REQUIRE(runCommands(compass, "printShortestEdges 55555555") ==
//             "Time For Shortest Edges: Dana Test\nEEL3701: 19\nPHY2048: 20");
// }



