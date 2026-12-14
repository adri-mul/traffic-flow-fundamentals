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
    vector<bool> griddedSegments;

    // Create all the cells in the first pass, doesn't link cells together
    for (int segmentIdx = 0; segmentIdx < roadSegments.size(); segmentIdx++) {
        RoadSegment roadSegment = roadSegments[segmentIdx];
        double segLength = sqrt(pow(roadSegment.toNode->x - roadSegment.fromNode->x, 2) +
                                pow(roadSegment.toNode->y - roadSegment.fromNode->y, 2));
        int numCells = segLength / gridSize;
        // resize cells now so we don't have to find space every time we add a cell
        cells.resize(cells.size() + numCells);
        for (int cellIdx = 0; cellIdx < numCells; cellIdx++) {
            unsigned short u_id = segmentIdx << 8 + cellIdx;
            Cell newCell = {.id=u_id};
            cells[cellIdx] = &newCell;
        }
    }

    // second pass to link cells
    for (int cellIdx = 0; cellIdx < cells.size(); cellIdx++) {
        int currSegmentIdx = cells[cellIdx]->id >> 8;
        int nextSegmentIdx = (cellIdx+1 < cells.size()) ? cells[cellIdx+1]->id >> 8 : -1;
        // checks if two cells are on the same road segment by their uniquely generated id
        if (cellIdx+1 < cells.size() && currSegmentIdx == nextSegmentIdx) {
            cells[cellIdx]->nextCells.push_back(cells[cellIdx+1]);
        }

        // if the next consecutive cell isn't on the same road segment, connect the current cell to the next road segment
        if (nextSegmentIdx >= 0) {
            // finds the next cell (nextSegmentIdx and cellIdx of 0)
            int nextCellIdx = findCellFromId(nextSegmentIdx << 8);
            if (nextCellIdx == -1) {
                cout << "Could not find cell with index " << nextCellIdx << endl;
            } else {
                cells[cellIdx]->nextCells.push_back(cells[nextCellIdx]);
            }
        }
    }
}

// initialization function to set up initial densities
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

// initialization function to set up initial flows
void RoadData::fillInitCellData(unsigned short cellId) {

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

// finds the cell index in cells from the unique id, returns -1 if no cell with that id found
int RoadData::findCellFromId(unsigned short cellId) {
    for (int i = 0; i < cells.size(); i++) {
        if (cells[i]->id == cellId) {
            return i;
        }
    }
    return -1;
}
