#pragma once

#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <cmath>

#include "roadNetwork.h"
#include "roadSegment.h"

using namespace std;

/*
Stores a grid of tiles which it collects data from every delta t time (delta t defined in main.cpp)
* Requests agents position data
* length is fixed by num_tile_row and num_tile_col (defined in main.cpp)
* densitySamples are the densities measured in each cell
*/
struct Cell {
    unsigned short id; // 0000sssscccccccc, s = road segment index, c = cell index
    double density;
    double velocity;
    double cellFlow;
    double downstreamFlow;
    double upstreamFlow;
    vector<Cell*> nextCells;
};

struct RoadData {
    int numTileRow; // deprecated
    int numTileCol; // deprecated
    int width; // deprecated
    int height; // deprecated
    vector<Cell*> cells;
    vector<double> densitySamples; // deprecated
    vector<int> directionArray; // at each grid index, stores the index of the next grid where vehicles should move to. // deprecated
    // constructor
    RoadData(int numTileRow, int numTileCol, int screenWidth, int screenHeight); // deprecated
    RoadData(double gridSize, RoadNetwork& network);
    // Functions
    void fillDensitySamples(const vector<int>& agentsPos, int numAgents); // deprecated
    void fillInitCellData(unsigned short cellId);
    void prettyPrint();
    void initDirectionArray(RoadSegment& rs); // deprecated
    int findCellFromPoint(double x, double y, double cellHeight, double cellWidth); // deprecated
    int findCellFromId(unsigned short cellId);

    // Attempt to save a data vector in a csv format, and return true if successful
    template<typename T>
    bool saveDataToCSV(vector<T> dataVector, const string& filepath, const string& csvHeaderAxisX, const string& csvHeaderAxisY) {
        try { 
            ofstream file(filepath);
            file << csvHeaderAxisX << "," << csvHeaderAxisY << "\n";
            for (int i = 0; i < dataVector.size(); i++) {
                file << i << "," << dataVector[i] << "\n";
            }
            file.close();
        } catch (const ostream::failure& e) {
            std::cout << "Error writing to file " << filepath << std::endl;
            return false;
        } catch (exception e) {
            std::cout << "Unresolved error in saving data to a CSV. Error occured in roadData.h in function saveDataToCSV." << std::endl;
            return false;
        }
        std::cout << "Wrote to file " << filepath << std::endl;
        return true;
    }

    template<typename T>
    bool saveDataToCSV(vector<T> dataVector, vector<int> varVector, const string& filepath, const string& csvHeaderAxisX, const string& csvHeaderAxisY) {
        try { 
            if (dataVector.size() != varVector.size()) {
                std::cout << "data and variable sizes must be the same! (roadData.h)" << std::endl;
                return false;
            }

            ofstream file(filepath);
            file << csvHeaderAxisX << "," << csvHeaderAxisY << "\n";
            for (int i = 0; i < dataVector.size(); i++) {
                file << varVector[i] << "," << dataVector[i] << "\n";
            }
            file.close();
        } catch (const ostream::failure& e) {
            std::cout << "Error writing to file " << filepath << std::endl;
            return false;
        } catch (exception e) {
            std::cout << "Unresolved error in saving data to a CSV. Error occured in roadData.h in function saveDataToCSV." << std::endl;
            return false;
        }
        std::cout << "Wrote to file " << filepath << std::endl;
        return true;
    }
};