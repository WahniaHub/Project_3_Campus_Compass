#pragma once
#include <string>
#include <map>
#include <unordered_map>
#include <vector>
using namespace std;

class CampusCompass {
private:
    map<int, string> locations; // map of location IDs to location names
    unordered_map<int, vector<pair<int,  int>>> edges; // map of one location ID to another location ID with the distance as the value
    unordered_map<string, vector<pair<int, pair<string, string>>>> classes; // map of class code to location ID and start/end times
    
public:
    CampusCompass(); // constructor
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
    bool ParseCommand(const string &command);
    void checkOutput();
};
