#include "CampusCompass.h"

#include <string>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

CampusCompass::CampusCompass() {
    // Initialize the locations and edges maps
    locations.clear();
    edges.clear();
}

static bool isValidClassCode(const string &class_code) {
    if (class_code.length() != 7) {
        return false; // Class code must be 7 characters long
    }
    string letters = class_code.substr(0, 3); // check the first three characters
    if (!all_of(letters.begin(), letters.end(), ::isalpha)) {
        return false; // First three characters must be letters
    }
    string numbers = class_code.substr(3); // check the last four characters
    if (!all_of(numbers.begin(), numbers.end(), ::isdigit)) {
        return false; // Last four characters must be digits
    }
    return true; // Valid class code
}

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {
    ifstream edges_file(edges_filepath);
    if (!edges_file.is_open()) {
        return false;
    }
    string line;
    getline(edges_file, line);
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
        Edge e1;
        e1.location = loc_id2;
        e1.distance = distance;

        Edge e2;
        e2.location = loc_id1;
        e2.distance = distance;
        // Store the edge in the edges map
        edges[loc_id1].push_back(e1);
        edges[loc_id2].push_back(e2); // Going both ways to represent an undirected graph

        locations[loc_id1] = loc_name1;
        locations[loc_id2] = loc_name2;
    }
    edges_file.close();

    //consideraton for how to import the class.csv file with the format classcode, locationid, start time, end time
    ifstream classes_file(classes_filepath);
    if (!classes_file.is_open()) {
        return false;
    }
    getline(classes_file, line);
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
        classes[class_code].push_back(make_pair(loc_id, make_pair(start_time, end_time)));
        classCodes.insert(class_code);
    }
    classes_file.close();
    return true;
}

bool CampusCompass::ParseCommand(const string &command) {
    if (command.empty()) {
        return false; // Invalid command
    }

    string raw = command; // Store the original command for error messages

    if (!raw.empty() && raw.back() == '\r'){
        raw.pop_back(); // Remove carriage return if present
    }

    auto fail = [&]() {
            cout << "unsuccessful" << endl;
            return false; 
        };

    try {
        istringstream iss(raw);
        string cmd;
        iss >> cmd;

        if (cmd == "insert"){
            //parses the command to extract the name, id, residence, and classes for the student to be inserted
            size_t q1 = command.find('"');
            size_t q2 = command.find('"', q1 == string::npos ? 0 : q1 + 1);
            if (q1 == string::npos || q2 == string::npos) {
                return fail(); // 
            }

            string name = command.substr(q1 + 1, q2 - q1 - 1); // Extract the name between the quotes
            istringstream rest(command.substr(q2 + 1)); // Create a new istringstream for the rest of the command
            string idStr;
            int residence, n;
            if (!(rest >> idStr >> residence >> n)) {
                return fail(); // Invalid command format
            }
            if (n < 1) {
                return fail(); // Invalid number of classes
            }

            set<string> codes;
            string c;
            int count = 0;
            while (rest >> c) {
                count++;
                if(!isValidClassCode(c) || !classes.count(c)) {
                    return fail(); // Invalid class code
                }
                codes.insert(c);
            }

            if (count != n || (int)codes.size() != n) {
                return fail(); // Number of classes does not match the specified number or duplicate class codes
            }

            if (!insertStudent(name, idStr, residence, codes)) {
                return fail(); // Insertion failed
            }
            cout << "successful" << endl;
            return true;
        }
        if (cmd == "remove"){
            string id;
            if (!(iss >> id)) {
                return fail(); // Invalid command format
            }
            if (!removeStudent(id)) {
                return fail(); // Removal failed
            }
            cout << "successful" << endl;
            return true;
        }
        if (cmd == "dropClass"){
            string id, class_code;
            if (!(iss >> id >> class_code)) {
                return fail(); // Invalid command format
            }
            if (!dropClass(id, class_code)) {
                return fail(); // Drop class failed
            }
            cout << "successful" << endl;
            return true;
        }
        if (cmd == "replaceClass"){
            string id, old_class_code, new_class_code;
            if (!(iss >> id >> old_class_code >> new_class_code)) {
                return fail(); // Invalid command format
            }
            if (!replaceClass(id, old_class_code, new_class_code)) {
                return fail(); // Replace class failed
            }
            cout << "successful" << endl;
            return true;
        }
        if (cmd == "removeClass"){
            string class_code;
            if (!(iss >> class_code)) {
                return fail(); // Invalid command format
            }
            if (!isValidClassCode(class_code)) {
                return fail(); // Invalid class code
            }
            int removed = removeClass(class_code);
            if (removed <= 0) { return fail(); } // No students affected
            cout << removed << endl;
            return true;
        }
        if (cmd == "toggleEdgesClosure") {
            int n;
            if (!(iss >> n) || n < 0) return fail();

            vector<pair<int,int>> toToggle;
            for (int i = 0; i < n; i++) {
                int a, b;
                if (!(iss >> a >> b)) return fail();       // fewer IDs than N promised
                toToggle.push_back({a, b});
            }

            for (const auto &p : toToggle) {
                toggleEdge(p.first, p.second);             // ONE call per pair; it flips both directions itself
            }
            cout << "successful" << endl;
            return true;
        }
        if (cmd == "checkEdgeStatus") {
            int loc_id1, loc_id2;
            if (!(iss >> loc_id1 >> loc_id2)) {
                return fail(); // Invalid command format
            }
            bool exists = false;
            bool open = false; 
            auto it1 = edges.find(loc_id1);
            if (it1 != edges.end()) {
                for (const auto &edge : it1->second) {
                    if (edge.location == loc_id2) {exists = true; open = edge.open; break;}
                }
            }
            cout << (!exists ? "DNE" : open ? "open" : "closed") << endl;
            return true;
        }
        if (cmd == "isConnected") {
            int loc_id1, loc_id2;
            if (!(iss >> loc_id1 >> loc_id2)) {
                return fail(); // Invalid command format
            }
            bool connected = isConnected(loc_id1, loc_id2);
            cout << (connected ? "successful" : "unsuccessful") << endl; // Print the connectivity status
            return true;
        }
        if (cmd == "printShortestEdges") {
            string id;
            if (!(iss >> id)) {
                return fail(); // Invalid command format
            }
            if (students.find(id) == students.end()) {
                return fail(); // Student does not exist
            }
            printShortestPath(id);
            return true;
        }
        if (cmd == "printStudentZone") {
            string id;
            if (!(iss >> id)) {
                return fail(); // Invalid command format
            }
            printZone(id);
            return true;
        }
        return fail(); // Unknown command
    }

    catch (...) {
        cout << "unsuccessful" << endl;
        return false; // Catch any exceptions and return unsuccessful
    }
}

bool CampusCompass::insertStudent(const string &name, const string &id, const int& residence, const set<string> &classes) {
    if (students.find(id) != students.end()) {
        return false; // Student already exists
    }
    if (id.length() != 8 || !all_of(id.begin(), id.end(), ::isdigit)) {
        return false; // Invalid ID
    }
    if (name.empty() || !all_of(name.begin(), name.end(), [](char c) { return isalpha(c) || isspace(c); })) {
        return false; // Invalid name by checking if name is empty or contains non-alphabetic characters (excluding spaces)
    }

    if (classes.size() > 6) {
        return false; // Student cannot have more than 6 classes
    }

    if (!locations.count(residence)) {
        return false; // Invalid residence hall ID
    }
    for (const auto &class_code : classes) {
        string letters = class_code.substr(0, 3); // check the first three characters
        if (letters.length() != 3 || !all_of(letters.begin(), letters.end(), ::isalpha)) {
            return false; // Invalid class code
        }
        string numbers = class_code.substr(3); // check the last four characters
        if (numbers.length() != 4 || !all_of(numbers.begin(), numbers.end(), ::isdigit)) {
            return false; // Invalid class code 
        }
    }
    student s;
    s.name = name;
    s.id = id;
    s.residence = residence;
    s.classes = classes;
    students[id] = s;
    return true;
}

bool CampusCompass::removeStudent(const string &id) {
    if (students.find(id) == students.end()) {
        return false; // Student does not exist
    }
    students.erase(id);
    return true;
}

bool CampusCompass::dropClass(const string &id, const string &class_code) {
    auto it = students.find(id);
    if (it == students.end()) {
        return false; // Student does not exist
    }
    if (classCodes.find(class_code) == classCodes.end()) {
        return false; // Class does not exist
    }
    student &s = it->second;
    if (s.classes.find(class_code) == s.classes.end()) {
        return false; // Student is not enrolled in the class
    }
    s.classes.erase(class_code);
    if (s.classes.size() == 0) {
        students.erase(it); // Remove student if they have no classes left
    }
    return true;
}


bool CampusCompass::replaceClass(const string &id, const string &old_class_code, const string &new_class_code) {
    auto it = students.find(id);
    if (it == students.end()) {
        return false; // Student does not exist
    }
    if (classCodes.find(old_class_code) == classCodes.end() || classCodes.find(new_class_code) == classCodes.end()) {
        return false; // One or both classes do not exist
    }
    student &s = it->second;
    if (s.classes.find(old_class_code) == s.classes.end()) {
        return false; // Student is not enrolled in the old class
    }
    if (s.classes.count(new_class_code)) {
        return false; // Student is already enrolled in the new class
    }
    s.classes.erase(old_class_code);
    s.classes.insert(new_class_code);
    return true;
}

int CampusCompass::removeClass(const string &class_code) {
    if (classCodes.find(class_code) == classCodes.end()) {
        return -1; // Class does not exist
    }
    vector<string> students_to_remove; // List of students to remove
    for (const auto &pair : students) {
        const student &s = pair.second;
        if (s.classes.count(class_code)) {
            students_to_remove.push_back(s.id); // Add student ID to the list
        }
    }

    for (const auto &id : students_to_remove) {
        dropClass(id, class_code); // Remove the class from each affected student's schedule
    }
    return int(students_to_remove.size()); // Return the number of students affected
}

bool CampusCompass::toggleEdge(int loc_id1, int loc_id2) {
    auto it1 = edges.find(loc_id1);
    auto it2 = edges.find(loc_id2);
    if (it1 == edges.end() || it2 == edges.end()) {
        return false; // One or both locations do not exist (safe measure just in case)
    }
    for (auto &edge : it1->second) {
        if (edge.location == loc_id2) {
            edge.open = !edge.open; // Toggle the edge status
            break;
        }
    }
    for (auto &edge : it2->second) {
        if (edge.location == loc_id1) {
            edge.open = !edge.open; // Toggle the edge status
            break;
        }
    }
    return true;
}

bool CampusCompass::edgeStatus(int loc_id1, int loc_id2) {
    auto it1 = edges.find(loc_id1);
    if (it1 == edges.end()) {
        return false; // Location 1 does not exist
    }
    for (const auto &edge : it1->second) {
        if (edge.location == loc_id2) {
            return edge.open; // Return the status of the edge
        }
    }
    return false; // Edge does not exist
}

bool CampusCompass::isConnected(int loc_id1, int loc_id2) {
    if (loc_id1 == loc_id2) {
        return true; // A location is always connected to itself
    }
    unordered_map<int, bool> visited; // Keep track of visited locations
    queue<int> q; // Queue for BFS
    q.push(loc_id1);
    visited[loc_id1] = true;
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        for (const auto &edge : edges[current]) {
            if (edge.open && !visited[edge.location]){
                if (edge.location == loc_id2) {
                    return true; // Found a path to loc_id2
                }
                q.push(edge.location);
                visited[edge.location] = true;
            }
        }
    }
    return false; // No path found
}

unordered_map<int, int> CampusCompass::dijkstra(int start_loc_id) {
    unordered_map<int, int> dist; // Map to store the shortest distance to each location
    for (const auto &pair : locations) {
        dist[pair.first] = INT_MAX; // Initialize distances to max integer limit
    }
    dist[start_loc_id] = 0; // Distance to the start location is 0
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; // Min-heap for Dijkstra's algorithm
    pq.push({0, start_loc_id});
    while (!pq.empty()) {
        int current_dist = pq.top().first;
        int current_loc = pq.top().second;
        pq.pop();
        if (current_dist > dist[current_loc]) {
            continue; // Skip if we have already found a better path
        }
        for (const auto &edge : edges[current_loc]) {
            if (edge.open) { // Only consider open edges
                int new_dist = current_dist + edge.distance;
                if (new_dist < dist[edge.location]) {
                    dist[edge.location] = new_dist;
                    pq.push({new_dist, edge.location});
                }
            }
        }
    }
    return dist; // Return the map of shortest distances
}

void CampusCompass::dijkstra(int start_loc_id, unordered_map<int, int>& dist, unordered_map<int, int>& parent) {
    for (const auto &pair : locations) {
        dist[pair.first] = INT_MAX; // Initialize distances to max integer limit
        parent[pair.first] = -1; // Initialize parent to -1 (no parent)
    }
    dist[start_loc_id] = 0; // Distance to the start location is 0
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; // Min-heap for Dijkstra's algorithm
    pq.push({0, start_loc_id});
    while (!pq.empty()) {
        int current_dist = pq.top().first;
        int current_loc = pq.top().second;
        pq.pop();
        if (current_dist > dist[current_loc]) {
            continue; // Skip if we have already found a better path
        }
        for (const auto &edge : edges[current_loc]) {
            if (edge.open) { // Only consider open edges
                int new_dist = current_dist + edge.distance;
                if (new_dist < dist[edge.location]) {
                    dist[edge.location] = new_dist;
                    parent[edge.location] = current_loc; // Update parent
                    pq.push({new_dist, edge.location});
                }
            }
        }
    }
}
void CampusCompass::printShortestPath(const string &id) {
    student s = students[id];
    unordered_map<int, int> distances = dijkstra(s.residence); // Get the shortest distances from the student's residence to all other locations


    cout << "Time For Shortest Edges: " << s.name << endl; // Print the student name and the shortest distances to each class they are enrolled in
    for (const auto &class_code : s.classes) {
        int loc = classes.at(class_code)[0].first; // Get the location ID for the class
        int d = distances[loc]; // Get the shortest distance to the class location
        cout << class_code << ": " << (d == INT_MAX ? -1 : d) << endl; // Print the class code and the shortest distance (or -1 if unreachable)
    }
}

void CampusCompass::printZone(const string &id) {
    student s = students[id];
    unordered_map<int, int> distances, parent;
    dijkstra(s.residence, distances, parent); // Get the shortest distances and parent locations

    //obtaining the nodes that are reachable from the student's residence and the classes they are enrolled in
    set<int> nodes;
    nodes.insert(s.residence);
    for (const auto &class_code : s.classes) {
        int loc = classes.at(class_code)[0].first; // Get the location ID for the class
        if (distances[loc] == INT_MAX) { continue; } // Skip if the location is not reachable from the residence
        for (int i = loc; i != s.residence; i = parent[i]) { // Traverse back to the residence using the parent map
            nodes.insert(i);  
        }
    }

    //a subgraph is created that represent all nodes that is traceable from both ends 
    vector<tuple<int, int, int>> subZone;
    for (int node : nodes) {
        auto it = edges.find(node);
        if (it == edges.end()) { continue; } // Skip if the node has no edges
        for (const auto &[location, distance, open] : it->second) {
            if (node < location && nodes.count(location) && open) { // Consider the edges that connect to other nodes in that sub-zone and that are open
                subZone.push_back(make_tuple(distance, node, location));
            }
        }
    }

    sort(subZone.begin(), subZone.end()); // Sort the edges in the sub-zone by distance

    // find the minimum spanning tree using Kruskal's algorithm
    unordered_map<int, int> unionFind; // Union-Find data structure to keep track of connected components
    for (int node : nodes) {
        unionFind[node] = node; // Initialize each node as its own parent
    }

    function<int(int)> find = [&](int node) { // Find the root of the connected component
        return unionFind[node] == node ? node : (unionFind[node] = find(unionFind[node]));
    };

    int totalDistance = 0;
    for (const auto &[distance, loc1, loc2] : subZone) {
        int root1 = find(loc1);
        int root2 = find(loc2);
        if (root1 != root2) { // If the two nodes are in different connected components, connect them and add the distance to the total
            unionFind[root1] = root2;
            totalDistance += distance;
        }
    }


    // Print the total distance of the minimum spanning tree for the student's zone
    cout << "Student Zone Cost For " << s.name << ": " << totalDistance << endl;
}

void CampusCompass::checkOutput(){
    for (const auto &edge : edges) { // check if the edges are being stored correctly
        int loc_id1 = edge.first;
        for (const auto &neighbor : edge.second) {
            int loc_id2 = neighbor.location;
            int distance = neighbor.distance;
            string loc_name1 = locations[loc_id1];
            string loc_name2 = locations[loc_id2];
            cout << "Edge: " << loc_name1 << " (" << loc_id1 << ") <-> " << loc_name2 << " (" << loc_id2 << "), Distance: " << distance << endl;
        }
    }

    for (const auto &cls : classes) { //check if the classes codes are being stored correctly
        string class_code = cls.first;
        for (const auto &class_info : cls.second) {
            int loc_id = class_info.first;
            string start_time = class_info.second.first;
            string end_time = class_info.second.second;
            string loc_name = locations[loc_id];
            cout << "Class: " << class_code << ", Location: " << loc_name << " (" << loc_id << "), Start Time: " << start_time << ", End Time: " << end_time << endl;
        }   
    }
}