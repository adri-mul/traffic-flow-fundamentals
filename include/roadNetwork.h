#pragma once

#include <vector>

#include "roadSegment.h"

using namespace std;

/*
Flag codes: 0xXXXX
0x000X
    * 0-4 = number of intersections, starting from East
    * 5 = 
0x00X0
    * 0-9 = number of intersections
*/

// Class to represent a road network through a graph
class RoadNetwork {
    private:
        vector<Intersection*> verts;
        vector<RoadSegment> roadSegments;
    public:
        void addVertices(vector<Intersection*> nodes);
        void addVertex(Intersection* n);
        void drawEdge(int n1, int n2);
        void addRoadSegment(Intersection* fromNode, Intersection* toNode, bool isOneWay);
        vector<Intersection*> getVertices() const { return verts; }
        vector<RoadSegment> getRoadSegments() const { return roadSegments; }
        void displayGraph();
        vector<Intersection*> pathfind_bfs(Intersection* start, Intersection* end);
};
