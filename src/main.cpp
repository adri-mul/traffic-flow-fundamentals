#include <SFML/Graphics.hpp>
#include "../include/roadNetwork.h"
#include "../include/synthesizeNetwork.h"
#include "../include/agents.h"
#include "../include/model.h"
#include "../include/ui/slider.h"
#include <cmath>

// Constants
const int NUM_VERTS = 10;
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int GRID_NUM_ROW = 40;
const int GRID_NUM_COL = 40;
const sf::Color GRAY(128, 128, 128);

// Parameters
const int NUM_AGENTS = 800;

void drawArrow(sf::RenderWindow& window, const Intersection* node1, const Intersection* node2, sf::Color color) {
	std::array line = {
		sf::Vertex{sf::Vector2f(node1->x, node1->y), color},
		sf::Vertex{sf::Vector2f(node2->x, node2->y), color}
	};
	window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);

	sf::Angle angle = sf::degrees(std::atan2(node2->y - node1->y, node2->x - node1->x) * 180.0 / M_PI);

	sf::CircleShape triangle(5.f, 3);
	triangle.setRotation(angle);
	triangle.setPosition({node2->x, node2->y});

	window.draw(triangle);
}

void drawRoadNetwork(sf::RenderWindow& window, const RoadNetwork& g) {
	for (Intersection* n : g.getVertices()) {
		sf::CircleShape nodeShape(5.f);
		nodeShape.setFillColor(GRAY);
		nodeShape.setPosition({n->x-5, n->y-5});
		for (const RoadSegment* conn : n->connections) {
			std::array line = {	// defines a line between the node and its connection
				sf::Vertex{sf::Vector2f(n->x, n->y), GRAY},
				sf::Vertex{sf::Vector2f(conn->toNode->x, conn->toNode->y), GRAY}
			};
			window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
			// drawArrow(window, n, conn, GRAY);
		}
		
		window.draw(nodeShape);
	}
}

void drawGrid(sf::RenderWindow& window) {
	double gridWidth = (static_cast<double>(SCREEN_WIDTH) / GRID_NUM_COL);
	// draw the columns
	for (int i = 1; i <= GRID_NUM_COL; i++) {
		std::array line {
			sf::Vertex{sf::Vector2f(gridWidth * i, 0), GRAY},
			sf::Vertex{sf::Vector2f(gridWidth * i, SCREEN_HEIGHT), GRAY}
		};
		window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
	}

	//draw the rows
	double gridHeight = (SCREEN_HEIGHT / GRID_NUM_ROW);
	for (int i = 1; i <= GRID_NUM_ROW; i++) {
		std::array line {
			sf::Vertex{sf::Vector2f(0, gridHeight * i), GRAY},
			sf::Vertex{sf::Vector2f(SCREEN_WIDTH, gridHeight * i), GRAY}
		};
		window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
	}

}

void drawAgents(sf::RenderWindow& window, const vector<int>& positions, sf::Color agentColor) {
	for (int i = 0; i < positions.size(); i++) {
		sf::CircleShape agent (5.f);
		agent.setFillColor(agentColor);
		agent.setPosition({positions[i*2]-2.5,positions[i*2+1]-2.5});
		window.draw(agent);
	}
}

sf::VertexArray createRoadGrid() {
	double gridWidth = (static_cast<double>(SCREEN_WIDTH) / GRID_NUM_COL);
	double gridHeight = (static_cast<double>(SCREEN_HEIGHT) / GRID_NUM_ROW);
	// Create a vertex array to quickly draw grid
	sf::VertexArray grid (sf::PrimitiveType::Triangles, GRID_NUM_COL * GRID_NUM_ROW * 6);

	// assign two triangles for each grid
	for (unsigned int row = 0; row < GRID_NUM_ROW; row++) {
		for (unsigned int col = 0; col < GRID_NUM_COL; col++) {
			int gridStartIdx = (row * GRID_NUM_COL + col) * 6;
			// triangle 1 (top right, winded clockwise)
			grid[gridStartIdx].position = sf::Vector2f(col * gridWidth, row * gridHeight);
			grid[gridStartIdx+1].position = sf::Vector2f(col*gridWidth, (row+1) * gridHeight);
			grid[gridStartIdx+2].position = sf::Vector2f((col+1)*gridWidth, row*gridHeight);

			// triange 2 (bottom left, winded clockwise)
			grid[gridStartIdx+3].position = sf::Vector2f((col+1) * gridWidth, row * gridHeight);
			grid[gridStartIdx+4].position = sf::Vector2f(col*gridWidth, (row+1)*gridHeight);
			grid[gridStartIdx+5].position = sf::Vector2f((col+1) * gridWidth, (row+1)*gridHeight);
		}
	}

	return grid;
}

void colorRoadGridByDensity(sf::VertexArray& grid, vector<double>& densities, double targetDensity = 10.0) {\
	// std::cout << "Samples: " << densities.size() << std::endl;
	sf::Color denseCellColor(255,112,112);
	sf::Color sparseCellColor(115,160,255);
	for (unsigned int row = 0; row < GRID_NUM_ROW; row++) {
		for (unsigned int col = 0; col < GRID_NUM_COL; col++) {
			int gridStartIdx = (row * GRID_NUM_COL + col) * 6;
    
			if (densities[row * GRID_NUM_COL + col] >= targetDensity) {
				for (int i = 0; i < 6; i++) {
					grid[gridStartIdx + i].color = denseCellColor;
				}
			} else {
				for (int i = 0; i < 6; i++) {
					grid[gridStartIdx + i].color = sparseCellColor;
				}
			}
			
		}
	}
	
}

int main() {

	sf::VertexArray roadGrid = createRoadGrid();
	// RoadNetwork g;
	// Greenshield g_shield;
	// cout << g_shield.max_flow << endl;
	// LWR<Greenshield>* lwr_model = new LWR(g_shield);
	// synthesizeNetworkFromFile("../data/sample_network_highway.json", g);
	cout << "Created roadGrid" << endl;

	Agents cars;
	cars.randAgentStates2D(NUM_AGENTS, SCREEN_WIDTH, SCREEN_HEIGHT);
	vector<int> agentPos = cars.broadcastAgentPositions();
	cout << "Created cars" << endl;
	// sample the densities at time t=0

	RoadData* roadData = new RoadData(GRID_NUM_ROW, GRID_NUM_COL, SCREEN_WIDTH, SCREEN_HEIGHT);
	cout << "Created roadData" << endl;
	// RoadSegment* road = g.getVertices()[0]->connections[0];
	roadData->fillDensitySamples(agentPos, agentPos.size()/2);
	cout << "Filled density samples" << endl;
	colorRoadGridByDensity(roadGrid, roadData->densitySamples, 2.0);
	cout << "Colored densities" << endl;
	// cout << endl;
	// cout << endl;
	// // loop through density samples and print to console
	// // for (int i = 0; i < road->data.densitySamples.size(); i++) {
	// // 	cout << "Sample " << i << " density: " << road->data.densitySamples[i] << endl;
	// // }
	// cout << endl;
	// cout << endl;

	// vector<double> velocities = lwr_model->modelVelocity(roadData->densitySamples);
	// vector<int> variables;
	// variables.reserve(velocities.size());
	// for (int i = 0; i < velocities.size(); i++) {
	// 	variables.push_back(100 + i * 10);
	// }
	// // Save density and velocity data to csv
	// roadData->saveDataToCSV(roadData->densitySamples, variables, "../data/density.csv", "distance (px)", "density (vehicles/px)");
	// roadData->saveDataToCSV(velocities, variables, "../data/velocity.csv", "distance (px)", "velocity");
	
	double sliderMax = 5.0 / (static_cast<double>(SCREEN_WIDTH) / static_cast<double>(GRID_NUM_COL) * 
							  static_cast<double>(SCREEN_HEIGHT) / static_cast<double>(GRID_NUM_ROW));
	Slider densitySlider(50.f, SCREEN_HEIGHT + 50.f, SCREEN_WIDTH-100.f, 10.f, 0.f, sliderMax);
	double targetDensity = 0.0;
	
	// rendering
	sf::RenderWindow window( sf::VideoMode( { SCREEN_WIDTH, SCREEN_HEIGHT + 200 } ), "Traffic Sim Project" );
	window.setVerticalSyncEnabled(true); 
	window.setFramerateLimit(60);
	// g.displayGraph();
	while ( window.isOpen() )
	{
		while ( const std::optional event = window.pollEvent() )
		{
			if ( event->is<sf::Event::Closed>() )
				window.close();
			
			densitySlider.handleEvent(*event, window);
			targetDensity = densitySlider.getValue();
		}

		window.clear(sf::Color::White);
		
		// drawRoadNetwork(window, g);
		colorRoadGridByDensity(roadGrid, roadData->densitySamples, targetDensity);
		window.draw(roadGrid);
		drawGrid(window);
		drawAgents(window, agentPos, sf::Color::Black);
		densitySlider.draw(window);
		window.display();
	}	

	// delete roadData;
}
