#pragma once

#include <string>
#include <vector>

using namespace std;

struct RoadSegment;

// struct to represent an intersection in a road network
struct Intersection {
    Intersection(double x, double y);
    Intersection(int id, const string& name, double x, double y);
    int id;
    string name;
    vector<RoadSegment*> connections;
    double x;
    double y;
    short flag;
};

// struct to represent a road in a road network
struct RoadSegment {
    Intersection* fromNode;
    Intersection* toNode;
    short numLanes = 1;
    bool isOneWay = false;
};