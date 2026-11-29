#include "CampusCompass.h"

#include <string>
#include <fstream>

using namespace std;

CampusCompass::CampusCompass() {
    // Initialize the locations and edges maps
    locations.clear();
    edges.clear();
}

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {
    ifstream edges_file(edges_filepath);
    if (!edges_file.is_open()) {
        return false;
    }
    string line;
    while (getline(edges_file, line)) {
        // Parse the line to extract location IDs and distance
        // The format is: location_id1,location_id2,location1, location2, distance
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);
        size_t pos4 = line.find(',', pos3 + 1);
        if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos || pos4 == string::npos) {
            continue; // Invalid line format, skip
        }
        int loc_id1 = stoi(line.substr(0, pos1)); // Convert substring to integer
        int loc_id2 = stoi(line.substr(pos1 + 1, pos2 - pos1 - 1)); // Convert substring to integer
        string loc_name1 = line.substr(pos2 + 1, pos3 - pos2 - 1); // Extract location name
        string loc_name2 = line.substr(pos3 + 1, pos4 - pos3 - 1); // Extract location name
        int distance = stoi(line.substr(pos4 + 1));

        // Store the edge in the edges map
        edges[loc_id1] = make_pair(loc_id2, distance);
        edges[loc_id2] = make_pair(loc_id1, distance); // Going both ways to represent an undirected graph

        locations[loc_id1] = loc_name1;
        locations[loc_id2] = loc_name2;
    }
    edges_file.close();

    //consideraton for how to import the class.csv file with the format classcode, locationid, start time, end time
    ifstream classes_file(classes_filepath);
    if (!classes_file.is_open()) {
        return false;
    }
    while (getline(classes_file, line)) {
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);
        if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos) {
            continue; // Invalid line format, skip
        }
        string class_code = line.substr(0, pos1);
        int loc_id = stoi(line.substr(pos1 + 1, pos2 - pos1 - 1)); // Convert substring to integer
        string start_time = line.substr(pos2 + 1, pos3 - pos2 - 1); // Extract start time
        string end_time = line.substr(pos3 + 1); // Extract end time    
        classes[class_code] = make_pair(loc_id, make_pair(start_time, end_time));
    }
    classes_file.close();
    return true;
}

bool CampusCompass::ParseCommand(const string &command) {
    
    bool is_valid = true; // replace with your actual validity checking

    return is_valid;
}
