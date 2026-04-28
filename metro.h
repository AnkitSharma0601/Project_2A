#ifndef METRO_H
#define METRO_H

#include <vector>
#include <string>
#include <map>

using namespace std;

struct Edge {
    int to;
    int time;
    int fare;
    string line;
};

class DelhiMetro {
    int V;
    map<int, string> stationNames;
    map<string, int> nameToId;
    vector<vector<Edge>> adj;

    string toLower(string s);

public:
    DelhiMetro(int v);
    void addStation(int id, string name);
    void addRoute(int u, int v, int t, int f, string line);
    void displayStations();
    void findShortestRoute(string src, string dest);
};

#endif