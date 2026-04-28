#include "metro.h"
#include <iostream>
#include <queue>
#include <climits>
#include <algorithm>
#include <iomanip>
#include <cctype> // IMPORTANT for tolower()

using namespace std;

// convert to lowercase
string DelhiMetro::toLower(string s)
{
    for (char &c : s)
        c = tolower(c);
    return s;
}

DelhiMetro::DelhiMetro(int v) : V(v), adj(v) {}

void DelhiMetro::addStation(int id, string name)
{
    stationNames[id] = name;
    nameToId[toLower(name)] = id;
}

void DelhiMetro::addRoute(int u, int v, int t, int f, string line)
{
    adj[u].push_back({v, t, f, line});
    adj[v].push_back({u, t, f, line});
}

void DelhiMetro::findShortestRoute(string src, string dest)
{
    cout << "SRC raw: [" << src << "]\n";
    cout << "DEST raw: [" << dest << "]\n";
    src = toLower(src);
    dest = toLower(dest);

    if (src == dest)
    {
        cout << "\n Source and Destination are the SAME station!\n";
        return;
    }

    if (nameToId.find(src) == nameToId.end() ||
        nameToId.find(dest) == nameToId.end())
    {
        cout << "\nInvalid station name!\n";
        return;
    }

    int start = nameToId[src];
    int end = nameToId[dest];

    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<int> fare(V, 0);
    vector<string> lineUsed(V, "");

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty())
    {
        pair<int, int> top = pq.top();
        int d = top.first;
        int u = top.second;

        if (d > dist[u])
            continue;

        for (auto &e : adj[u])
        {
            if (dist[e.to] > dist[u] + e.time)
            {
                dist[e.to] = dist[u] + e.time;
                parent[e.to] = u;
                fare[e.to] = fare[u] + e.fare;
                lineUsed[e.to] = e.line;
                pq.push(make_pair(dist[e.to], e.to));
            }
        }
    }

    if (dist[end] == INT_MAX)
    {
        cout << "\nRoute not found!\n";
        return;
    }

    // path reconstruction
    vector<int> path;
    for (int v = end; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());
    int stoppages = path.size() - 1;

    // count interchanges
    int changes = 0;
    string prev = "";
    for (int i = 1; i < path.size(); i++)
    {
        string curr = lineUsed[path[i]];
        if (prev != "" && curr != prev)
            changes++;
        prev = curr;
    }

    // output
    cout << "\n===== JOURNEY DETAILS =====\n";

    cout << "From: " << stationNames[start]
         << " -> " << stationNames[end] << "\n";

    cout << "Total Time: " << dist[end] << " mins\n";
    cout << "Total Fare: Rs." << fare[end] << "\n";
    cout << "Interchanges: " << changes << "\n";
    cout << "Stoppages: " << stoppages << "\n\n";

    cout << "Route:\n";

    for (int i = 0; i < path.size(); i++)
    {
        cout << stationNames[path[i]];
        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\n===========================\n";
}

void DelhiMetro::displayStations()
{
    cout << "\nAvailable Stations:\n";
    for (auto &x : stationNames)
    {
        cout << setw(3) << x.first << " : " << x.second << endl;
    }
}