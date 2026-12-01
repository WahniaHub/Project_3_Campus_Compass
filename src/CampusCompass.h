#pragma once
#include <string>
#include <map>
#include <unordered_map>
#include <vector>
#include <set>
#include <algorithm>
#include <queue>
#include <climits>
#include <tuple>
#include <limits>
using namespace std;

struct Edge {
    int location;
    int distance;
    bool open = true; // default to open
};

struct student {
    string name;
    string id;
    set<string> classes; // set of class codes
    int residence; // residence hall id 
    set<string> schedule; // set of class codes in the student's schedule
};

class CampusCompass {
private:
    map<int, string> locations; // map of location IDs to location names
    set<string> classCodes; // set of class codes
    unordered_map<int, vector<Edge>> edges; // map of one location ID to another location ID with the distance as the value
    unordered_map<string, vector<pair<int, pair<string, string>>>> classes; // map of class code to location ID and start/end times
    map<string, student> students; // map of student ID to student struct
    
    
public:
    CampusCompass(); // constructor
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath); // parse the CSV files and populate the data structures
    bool ParseCommand(const string &command); // parse a command and execute the corresponding action
    void checkOutput(); // check if the data structures are populated correctly
    bool insertStudent(const string &name, const string &id, const int &residence, const set<string> &classes); // insert a new student into the students map
    bool removeStudent(const string &id); // remove a student from the students map
    bool dropClass(const string &id, const string &class_code); // remove a class from a student's schedule
    bool replaceClass(const string &id, const string &old_class_code, const string &new_class_code); // replace a class in a student's schedule with a new class
    int removeClass(const string &class_code); // remove a class from the classes map and from all students' schedules, return the number of students affected
    bool toggleEdge(int loc_id1, int loc_id2); // toggle the status of an edge between two locations
    bool edgeStatus(int loc_id1, int loc_id2); // check the status of an edge between two locations
    bool isConnected(int loc_id1, int loc_id2); // check if two locations are connected by any path
    unordered_map<int, int> dijkstra(int start_loc_id); //helper function using the dijkstra's algorithm to find the shortest path from a starting location to all other locations, returning a map of location IDs to their shortest distances
    void dijkstra(int start_loc_id, unordered_map<int, int>& dist, unordered_map<int, int>& parent); //helper function using the dijkstra's algorithm to find the shortest path from a starting location to a specific end location, returning a map of location IDs to their shortest distances
    void printShortestPath(const string &id); // print the shortest path for a student based on their ID
    void printZone(const string &id); // print the zone for a student based on their ID
};
