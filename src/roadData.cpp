#include "..\include\roadData.h"

RoadData::RoadData(int numTileRow, int numTileCol, int screenWidth, int screenHeight)
{
    this->numTileRow = numTileRow;
    this->numTileCol = numTileCol;
    this->width = screenWidth;
    this->height = screenHeight;
}

RoadData::RoadData(double gridSize, RoadNetwork& network) {

    // convert road network into an array of cells
    vector<RoadSegment> roadSegments = network.getRoadSegments();

    for (int segmentIdx = 0; segmentIdx < roadSegments.size(); segmentIdx++) {
        RoadSegment roadSegment = roadSegments[segmentIdx];
        double segLength = sqrt(pow(roadSegment.toNode->x - roadSegment.fromNode->x, 2) +
                                pow(roadSegment.toNode->y - roadSegment.fromNode->y, 2));
        int numCells = segLength / gridSize;
        // resize cells now so we don't have to find space every time we add a cell
        cells.resize(cells.size() + numCells);
        for (int cellIdx = 0; cellIdx < numCells; cellIdx++) {
            Cell newCell = {};
            if (cellIdx+1 < cells.size()) {
                newCell.nextCells.push_back(cells[cellIdx+1]);
            } else {//you can link cells to the neighboring cells. wann aconnect one cell to the other but it's on different road segments.
                // Index out of bounds error possible here
                // Create a new cell on the next road segment so current cell can link
                // after, remove duplicates
                RoadSegment* nextRoadSegment = &roadSegments.at(segmentIdx);
                if (nextRoadSegment) {
                    newCell.nextCells.push_back(nextRoadSegment.);
                }
            }
            cells[cellIdx] = &newCell;
        }
    }

    for (RoadSegment roadSegment : network.getRoadSegments()) {
        double segLength = sqrt(pow(roadSegment.toNode->x - roadSegment.fromNode->x, 2) +
                                pow(roadSegment.toNode->y - roadSegment.fromNode->y, 2));
        int numCells = segLength / gridSize;
        // resize cells now so we don't have to find space every time we add a cell
        cells.resize(cells.size() + numCells);
        for (int cellIdx = 0; cellIdx < numCells; cellIdx++) {
            Cell newCell = {};
            if (cellIdx+1 < cells.size()) {
                newCell.nextCells.push_back(cells[cellIdx+1]);
            }//you can link cells to the neighboring cells. wann aconnect one cell to the other but it's on different road segments.
            cells[cellIdx] = &newCell;
        }
    }
}

void RoadData::fillDensitySamples(const vector<int>& agentsPos, int numAgents)
{
    // calculate size of density sample vector (number of samples)
    int numberOfDensitySamples = numTileCol * numTileRow;
    // clears the density data
    densitySamples.assign(numberOfDensitySamples, 0.0);
    double cellWidth = (width / numTileCol);
    double cellHeight = (height / numTileRow);
    // loops over each agent
    for (int agent = 0; agent < numAgents; agent++) {
        // find the cell which the agent is currently in
        int cell = findCellFromPoint(agentsPos[agent*2], agentsPos[agent*2+1], cellHeight, cellWidth);
        
        // temporarily store the vehicle/pedestrian count in that cell rather than the density
        densitySamples[cell]++;
    }
    double area = static_cast<double>(cellWidth * cellHeight);

    // convert all the values to density
    for (int i = 0; i < densitySamples.size(); i++) {
        densitySamples[i] = static_cast<double>(densitySamples[i]) / area;
    }
}

void RoadData::prettyPrint() {
    for (int row = 0; row < numTileRow; row++) {
        for (int col = 0; col < numTileCol; col++) {
            cout << "[" << densitySamples[row * numTileCol + col] << "]";
        }
        cout << endl;
    }
}

// sets up the directionArray for a single road segment.
void RoadData::initDirectionArray(RoadSegment& rs) {
    double cellWidth = (width / numTileCol);
    double cellHeight = (height / numTileRow);
    Intersection* fromNode = rs.fromNode;
    Intersection* toNode = rs.toNode;
    int gridIndexFromNode = findCellFromPoint(fromNode->x, fromNode->y, cellHeight, cellWidth);
    int gridIndexToNode = findCellFromPoint(toNode->x, toNode->y, cellHeight, cellWidth);
}

// finds the grid cell number for any point (x, y) within the screen.
int RoadData::findCellFromPoint(double x, double y, double cellHeight, double cellWidth) {
    
    int cellRow = y / cellHeight;
    int cellCol = x / cellWidth;
    return cellRow * numTileCol + cellCol;
}
