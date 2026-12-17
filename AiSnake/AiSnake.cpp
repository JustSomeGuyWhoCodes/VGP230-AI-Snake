#include "AiSnake.h"
#include "raylib.h"
#include <time.h>
#include <queue>
#include <algorithm>
#include <iostream>
#include <stack>
#include <cmath>
#include <utility>


void AiSnake::Main()
{
	Start();

	int width = COLS * NODE_SIZE;
	int height = ROWS * NODE_SIZE;

	InitWindow(width, height, "Ai Snake Game");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		Update();
		EndDrawing();
	}

	CloseWindow();
}


Node* findAnUnblockedNode (vector<vector<Node>>& grid)
{
	SetRandomSeed(time(0));
	int ranRow, randCol; // 3, 8

	do
	{
		ranRow = GetRandomValue(0, grid.size() - 1);
		randCol = GetRandomValue(0, grid[0].size() - 1);
	} while (grid[ranRow][randCol].blocked || grid[ranRow][randCol].startEnd);

	return &grid[ranRow][randCol];
}


void AiSnake::Start() 
{ 
	// populate the grid
	for (int row = 0; row < ROWS; row++)
	{
		vector<Node> rowNodes;
		float y = NODE_SIZE * row;
		for (int col = 0; col < COLS; col++)
		{
			float x = NODE_SIZE * col;
			Node node = Node (row, col, {x, y}, NODE_SIZE);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}

	for (int i = 1; i <= HOTZONE_COUNT; i++)
	{
		int peakRow = GetRandomValue(0, ROWS - 1);
		int peakCol = GetRandomValue(0, COLS - 1);

		GenerateHotzone(peakRow, peakCol);
	}

	int blockedPercentage = grid.size() * grid[0].size() * 0.3; // 30% grid blocked
	
	for (int i = 0 ; i < blockedPercentage; i++)
		findAnUnblockedNode(grid)->blocked = true;



	start = findAnUnblockedNode(grid);
	start->fillColor = BLUE;
	start->startEnd = true;
	start->text = "S";

	end = findAnUnblockedNode(grid);
	end->fillColor = GREEN;
	end->startEnd = true;
	end->text = "E";


	DJK(start, end);
}

void AiSnake::Update()
{
	frameCounter++;

	if (frameCounter % 5 == 0)
	{
		currentStep++;
	}

	for (int i = 0; i < grid.size(); i++)
	{
		for (int j = 0; j < grid[i].size(); j++)
		{
			grid[i][j].Draw();
		}
	}

	for (Node* node : aStarTracedPath)
	{
		if (node->step <= currentStep && !node->startEnd)
		{
			node->fillColor = aStarColor;
			node->DrawPath();

			DrawRectangleLines(node->position.x,
				node->position.y, node->size,
				node->size, node->outlineColor);
		}
	}

	for (Node* node : djkTracedPath)
	{
		if (node->step <= currentStep && !node->startEnd)
		{
			node->fillColor = djkColor;
			node->DrawPath();

			DrawRectangleLines(node->position.x,
				node->position.y, node->size,
				node->size, node->outlineColor);
		}
	}


}

void AiSnake::BFS (Node* start, Node* end)
{
	std::queue<Node*> openSet;
	openSet.push(start);
	start->visited = true;

	start->step = 0;

	while (!openSet.empty())
	{
		Node* current = openSet.front();
		openSet.pop();

		if (current->AtTheSameSpot(* end))
		{
			while (current != start)
			{
				bfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(bfsTracedPath.begin(), bfsTracedPath.end());

			return;
		}
	
		
		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->visited = true;
				neighbor->parent = current;

				// getting the step number
				neighbor->step = current->step + 1;


				// display the step number
				if (!neighbor->startEnd)
				{
					neighbor->text = std::to_string(neighbor->step);
				}



				openSet.push(neighbor);
			}
		}
	}

	std::cout << "No path found from start to end." << std::endl;
}

void AiSnake::DFS(Node* start, Node* end)
{
	std::stack<Node*> openSet;
	openSet.push(start);
	start->visited = true;

	start->step = 0;

	while (!openSet.empty())
	{
		Node* current = openSet.top();
		openSet.pop();

		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				bfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(bfsTracedPath.begin(), bfsTracedPath.end());

			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->visited = true;
				neighbor->parent = current;

				// getting the step number
				neighbor->step = current->step + 1;


				// display the step number
				if (!neighbor->startEnd)
				{
					neighbor->text = std::to_string(neighbor->step);
				}



				openSet.push(neighbor);
			}
		}
	}

	std::cout << "No path found from start to end." << std::endl;
}

void AiSnake::DJK(Node* start, Node* end)
{
	djkTracedPath.clear();

	for (auto& row : grid)
	{
		for (auto& node : row)
		{
			node.Reset();
		}
	}

	auto Compare = [](std::pair<Node*, float> a,
		std::pair<Node*, float> b)
		{
			return a.second > b.second;
		};

	std::priority_queue<std::pair<Node*, float>,
		vector<std::pair<Node*, float>>,
		decltype(Compare)> openSet(Compare);

	start->step = 0;
	start->gCost = 0;

	std::pair<Node*, float> entry(start, start->gCost);
	openSet.push(entry);

	while (!openSet.empty())
	{
		std::pair<Node*, float> currentPairing = openSet.top();
		Node* current = currentPairing.first;
		openSet.pop();

		if (current->visited)
		{
			continue;
		}

		current->visited = true;

		if (current->AtTheSameSpot(*end))
		{
			while (current != start)
			{
				djkTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(djkTracedPath.begin(),
				djkTracedPath.end());

			return;
		}

		for (Node* neighbor : GetNeighbors(current))
		{
			if (neighbor->visited || neighbor->blocked)
			{
				continue;
			}

			float tentativeCost = current->gCost + neighbor->weight;

			if (tentativeCost < neighbor->gCost)
			{
				neighbor->gCost = tentativeCost;
				neighbor->parent = current;
				neighbor->step = current->step + 1;

				if (!neighbor->startEnd)
				{
					neighbor->text = std::to_string(neighbor->step);
				}

				std::pair<Node*, float> entry(neighbor, neighbor->gCost);
				openSet.push(entry);
			}
		}
	}

	std::cout << "No viable path for Dijkstra\n";
}

void AiSnake::AStar(Node* start, Node* end)
{
	aStarTracedPath.clear();

	for (auto& row : grid)
	{
		for (auto& node : row)
		{
			node.Reset();
		}
	}

	auto Compare = [](std::pair<Node*, float> a,
		std::pair<Node*, float> b)
		{
			if (a.second == b.second)
			{
				return a.first->hCost > b.first->hCost;
			}

			return a.second > b.second;
		};

	std::priority_queue<std::pair<Node*, float>,
		vector<std::pair<Node*, float>>,
		decltype(Compare)> openSet(Compare);

	start->step = 0;
	start->gCost = 0;

	start->hCost = std::abs(start->row - end->row)
		+ std::abs(start->col - end->col);

	start->fCost = start->gCost + start->hCost;

	std::pair<Node*, float> entry(start, start->fCost);
	openSet.push(entry);

	while (!openSet.empty())
	{
		std::pair<Node*, float> currentPairing = openSet.top();
		Node* current = currentPairing.first;
		openSet.pop();

		if (current->visited)
		{
			continue;
		}

		current->visited = true;

		if (current->AtTheSameSpot(*end))
		{
			while (current != start)
			{
				aStarTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(aStarTracedPath.begin(),
				aStarTracedPath.end());

			return;
		}

		for (Node* neighbor : GetNeighbors(current))
		{
			if (neighbor->visited || neighbor->blocked)
			{
				continue;
			}

			float tentativeCost = current->gCost + neighbor->weight;

			if (tentativeCost < neighbor->gCost)
			{
				neighbor->gCost = tentativeCost;
				neighbor->parent = current;
				neighbor->step = current->step + 1;

				neighbor->hCost = std::abs(neighbor->row - end->row)
					+ std::abs(neighbor->col - end->col);

				neighbor->fCost = neighbor->gCost + neighbor->hCost;

				if (!neighbor->startEnd)
				{
					neighbor->text = std::to_string(neighbor->step);
				}

				std::pair<Node*, float> entry(neighbor, neighbor->fCost);
				openSet.push(entry);
			}
		}
	}

	std::cout << "No viable path for AStar\n";
}



std::vector<Node*> AiSnake::GetNeighbors (Node* node)
{
	std::vector<Node*> neightbors;

	auto isWithinGrid = [&](int row, int col) -> bool
	{
		return row >= 0 &&
			   col >= 0 &&
			   row < ROWS &&
			   col < COLS;
	};

	if (isWithinGrid(node->row - 1, node->col))
		neightbors.push_back(&grid[node->row - 1][node->col]);
	
	if (isWithinGrid(node->row + 1, node->col))
		neightbors.push_back(&grid[node->row + 1][node->col]);
		
	if (isWithinGrid(node->row, node->col - 1))
		neightbors.push_back(&grid[node->row][node->col - 1]);

	if (isWithinGrid(node->row, node->col + 1))
		neightbors.push_back(&grid[node->row][node->col + 1]);

	return neightbors;
}

bool AiSnake::IsOutsideGrid(int row, int col)
{
	return row >= ROWS || row < 0 || col >= COLS || col < 0;
}

void AiSnake::GenerateHotzone(int peakRow, int peakCol)
{
	int radius = HOTZONE_RADIUS;

	for (int i = peakRow - radius; i <= peakRow + radius; i++)
	{
		for (int j = peakCol - radius; j <= peakCol + radius; j++)
		{
			if (IsOutsideGrid(i, j))
			{
				continue;
			}

			int rowDistance = std::abs(peakRow - i);
			int colDistance = std::abs(peakCol - j);

			int distance = std::max(rowDistance, colDistance);

			int weight = 5 - distance;

			if (weight <= 0)
			{
				weight = 1;
			}

			grid[i][j].weight = std::max(grid[i][j].weight, weight);
		}
	}
}