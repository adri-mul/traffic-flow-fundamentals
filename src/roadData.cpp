#include "..\include\roadData.h"

RoadData::RoadData(int numTileRow, int numTileCol, int screenWidth, int screenHeight)
{
    this->numTileRow = numTileRow;
    this->numTileCol = numTileCol;
    this->width = screenWidth;
    this->height = screenHeight;
}

void RoadData::fillDensitySamples(const vector<int>& agentsPos, int numAgents)
{
    // calculate size of density sample vector (number of samples)
    int numberOfDensitySamples = static_cast<int>(numTileCol * numTileRow);
    // clears the density data
    densitySamples.assign(numberOfDensitySamples, 0.0);

    int cellWidth = (width / numTileCol);
    int cellHeight = (height / numTileRow);
    // loops over each agent
    for (int agent = 0; agent < numAgents; agent++) {
        // find the cell which the agent is currently in
        int cellCol = agentsPos[agent*2] / (cellWidth);
        int cellRow = agentsPos[agent*2+1] / (cellHeight);
        int cell = cellRow * numTileCol + cellCol;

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
