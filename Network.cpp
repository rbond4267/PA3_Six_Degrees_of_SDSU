#include "Network.h"
#include <unordered_map>
#include <iostream>

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }
    return index_.at(name);
}

// ===================== SETUP =====================

// TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE];
    
    for (int i = 0; i < MAX_PEOPLE; i++) {
        people_[i] = nullptr;
    }
    
}

// TODO 7: free every Person and the people_ array.
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    for (int i = 0; i < MAX_PEOPLE; i++) {
        delete people_[i];
    }
    
    delete[] people_;
}

// TODO 8: open the network file and build the network.
//   The file has two kinds of lines:
//     PERSON <name> <bio>     name is one word. bio is the rest of the line.
//     FRIENDS <name> <name>
//   - If the file will not open, print exactly:
//       Error: could not open file <fileName>
//   - For PERSON: if the name is already in the network, print exactly:
//       Error: <name> is listed twice.
//     Otherwise add a vertex, make the Person, and store name -> vertex in index_.
//   - For FRIENDS: if either name is not in the network, print exactly:
//       Error: <name> is not in the network.
//     If the friendship is to yourself or is listed twice, print exactly:
//       Error: bad friendship <name> <name>.
//   - Any other line: print exactly:
//       Error: unknown line: <line>
//   - Return false right after printing any error. Return true at the end.
bool Network::load(const std::string& fileName) {
    
    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cout << "Error: could not open file " << fileName << std::endl;
        return false;
    }
    
    std::string line;
    while (nextLine(file, line)) {
        std::string keyword, rest;
        
        splitFirst(line, keyword, rest);
        
        if (keyword == "PERSON") {
            std::string name, bio;
            splitFirst(rest, name, bio);
            
            if (index_.count(name) != 0) {
                std::cout << "Error: " << name << " is listed twice." << std::endl;
                return false;
            }
            
            int vertex = graph_.addVertex();

            people_[vertex] = new Person(name, bio);
            index_[name] = vertex;
            
        }
        else if (keyword == "FRIENDS") {
            std::string name, friendName;
            splitFirst(rest, name, friendName);
            
            int a = indexOf(name);

            if (a == -1) {
                std::cout << "Error: " << name << " is not in the network." << std::endl;
                return false;
            }
            
            int b = indexOf(friendName);

            if (b == -1) {
                std::cout << "Error: " << friendName << " is not in the network." << std::endl;
                return false;
            }
            
            if (a == b || graph_.hasEdge(a, b)) {
                std::cout << "Error: bad friendship " << name << " " << friendName << "." << std::endl;
                return false;
            }
            
            graph_.addEdge(a, b);
        }
        else {
            std::cout << "Error: unknown line: " << line << std::endl;
            return false;
        }
    }
    return true;
}

// ===================== SEARCHING =====================

// TODO 9: breadth-first search from start.
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.
void Network::bfs(int start, int* parent, int* dist) const {
    for (int v = 0; v < graph_.numVertices(); v++) {
        parent[v] = -1;
        dist[v] = -1;
    }
    
    Queue<int> visitOrder;
    parent[start] = -1;
    dist[start] = 0;
    
    visitOrder.enqueue(new int(start));
    
    while (!visitOrder.isEmpty()) {
        int* currPersonPtr = visitOrder.dequeue();
        int currPerson = *currPersonPtr;
        delete currPersonPtr;
        
        Node<int>* neighbor = graph_.neighbors(currPerson);
        
        while (neighbor != nullptr) {
            int next = *neighbor->data;
            
            if (dist[next] == -1) {
                parent[next] = currPerson;
                dist[next] = dist[currPerson] + 1;
                visitOrder.enqueue(new int(next));
            }
            
            neighbor = neighbor->next;
        }
    }
    
}

// TODO 10: print how a and b are connected.
//   - If a name is not in the network, print exactly (check a first):
//       Error: <name> is not in the network.
//   - If a and b are the same person, print exactly:
//       That is the same person.
//   - If there is no path, print exactly:
//       <a> and <b> are not connected.
//   - Otherwise print exactly two lines:
//       Degrees of separation: <d>
//       Path: <a> -> <name> -> ... -> <b>
//   Hint: parent[] walks the path BACKWARD, from b to a.
void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    int person1 = indexOf(a);
    int person2 = indexOf(b);
    
    if (person1 == -1) {
        std::cout << "Error: " << a << " is not in the network." << std::endl;
        return;
    }
    
    if (person2 == -1) {
        std::cout << "Error: " << b << " is not in the network." << std::endl;
        return;
    }
    
    if (person1 == person2) {
        std::cout << "That is the same person." << std::endl;
        return;
    }
    
    int n = graph_.numVertices();
    int* parent = new int[n];
    int* dist = new int[n];
    
    bfs(person1, parent, dist);
    
    if (dist[person2] == -1) {
        std::cout << a << " and " << b << " are not connected." << std::endl;

        delete[] parent;
        delete[] dist;
        return;
    }
    
    int* path = new int[n];
    int pathSize = 0;
    
    int currPerson = person2;
    while (currPerson != -1) {
        path[pathSize] = currPerson;
        pathSize++;
        currPerson = parent[currPerson];
    }
    
    std::cout << "Degrees of separation: " << dist[person2] << std::endl;
    std::cout << "Path: ";
    for (int i = pathSize - 1; i >= 0; i--) {
        if (i < pathSize - 1) {
            std::cout << " -> ";
        }

        std::cout << people_[path[i]]->getName();
    }
    std::cout << std::endl;
    
    delete[] path;
    delete[] parent;
    delete[] dist;
}

// TODO 11: suggest new friends for name: friends of friends who are not
// already friends with name, and are not name.
//   - If name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   - Otherwise print:
//       Friend suggestions for <name>:
//     then one line per suggestion, in vertex order (the order people appear in the file):
//         <suggestion> (<k> mutual)
//     where k is how many friends they share with name.
//     If there are none, print:
//         (none)
void Network::suggestFriends(const std::string& name) const {
    int person = indexOf(name);
    
    if (person == -1 ) {
        std::cout << "Error: " << name << " is not in the network." << std::endl;
        return;
    }
    
    int n = graph_.numVertices();
    int* mutual = new int[n];

    for (int v = 0; v < n; v++) {
        mutual[v] = 0;
    }
    
    Node<int>* friendNode = graph_.neighbors(person);
    
    while (friendNode != nullptr) {
        int friendVertex = *friendNode->data;
        
        Node<int>* friendOfFriend = graph_.neighbors(friendVertex);

        while (friendOfFriend != nullptr) {
            int candidate = *friendOfFriend->data;
            
            mutual[candidate]++;

            friendOfFriend = friendOfFriend->next;
        }
        
        friendNode = friendNode->next;
    }

    std::cout << "Friend suggestions for " << name << ":" << std::endl;

    int suggestionCount = 0;

    for (int v = 0; v < n; v++) {
        if (v != person && mutual[v] > 0 && !graph_.hasEdge(person, v)) {
            std::cout << "  " << people_[v]->getName() << " (" << mutual[v] << " mutual)" << std::endl;
            suggestionCount++;
        }
    }

    if (suggestionCount == 0) { std::cout << "  (none)" << std::endl; }

    delete[] mutual;
}

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    group[v] = groupNumber;

    Node<int>* neighbor = graph_.neighbors(v);

    while (neighbor != nullptr) {
        int next = *neighbor->data;

        if (group[next] == 0) {
            markGroup(next, group, groupNumber);
        }

        neighbor = neighbor->next;
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int n = graph_.numVertices();
    int* group = new int[n];
    
    for (int v = 0; v < n; v++) {
        group[v] = 0;
    }
    
    int groupCount = 0;
    for (int v = 0; v < n; v++) {
        if (group[v] == 0)  {
            groupCount++;
            markGroup(v, group, groupCount);
        }
    }
    
    std::cout << "Friend groups: " << groupCount << std::endl;
    
    for (int g = 1; g <= groupCount; g++) {
        int size = 0;

        for (int v = 0; v < n; v++) {
            if (group[v] == g) {
                size++;
            }
        }
        
        bool firstName = true;
        
        std::cout << "Group " << g << " (" << size << "): ";
        for (int v = 0; v < n; v++) {
            if (group[v] == g) {
                if (!firstName) {
                    std::cout << ", ";
                }

                std::cout << people_[v]->getName();
                firstName = false;
            }
        }

        std::cout << std::endl;
    }

    delete[] group;
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
void Network::hashReport() const {
    std::cout << "Names: " << index_.size() << "\n";
    std::cout << "Buckets: " << index_.bucket_count() << "\n";
    std::cout << "Load factor: " << index_.load_factor() << "\n";
    
    std::size_t maxBucketSize = 0;
    
    for (std::size_t bucketIndex = 0; bucketIndex < index_.bucket_count(); bucketIndex++) {
        if (index_.bucket_size(bucketIndex) > 0) {
            std::size_t currBucketSize = index_.bucket_size(bucketIndex);
            if (currBucketSize > maxBucketSize) {
                maxBucketSize = currBucketSize;
            }
            
            std::cout << "Bucket " << bucketIndex << ": ";
        
            for (std::size_t v = 0; v < index_.bucket_size(bucketIndex); v++) {
                std::cout << "#";
            }
            
            for (int v = 0; v < graph_.numVertices(); v++) {
                Person* personAtVertex = people_[v];
                std::string personName = personAtVertex->getName();
                std::size_t bucket = index_.bucket(personName);
                
                if (bucket == bucketIndex) {
                    std::cout << " " << personName;
                }
            }
            std::cout << std::endl;
        }
    }
    std::cout << "Longest chain: " << maxBucketSize << std::endl;
}
