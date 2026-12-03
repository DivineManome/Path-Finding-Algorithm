#include "AiSnake.h"
#include "raylib.h"
#include <time.h>
#include <queue>
#include <algorithm>
#include <iostream>
#include <stack>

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


Node* findAnUnblockedNode(vector<vector<Node>>& grid)
{
	SetRandomSeed(time(0));
	int ranRow, randCol; // 3, 8

	do
	{
		ranRow = GetRandomValue(0, grid.size() - 1);
		randCol = GetRandomValue(0, grid[0].size() - 1);
	} while (grid[ranRow][randCol].blocked || grid[ranRow][randCol].startEnd || grid[ranRow][randCol].blocked == true);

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
			Node node = Node(row, col, { x, y }, NODE_SIZE);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}


	int blockedPercentage = grid.size() * grid[0].size() * 0.3; // 30% grid blocked

	for (int i = 0; i < blockedPercentage; i++)
		findAnUnblockedNode(grid)->blocked = true;



	start = findAnUnblockedNode(grid);
	start->fillColor = BLUE;
	start->startEnd = true;
	start->text = "S";

	end = findAnUnblockedNode(grid);
	end->fillColor = GREEN;
	end->startEnd = true;
	end->text = "E";

	//CreateHotzones();

	DFS(start, end);
}

void AiSnake::Update()
{
	if (lookAtPathFound)
	{
		if (iIndex <= bfsTracedPath.size() - 2)
		{
			if (timer <= 0)
			{
				bfsTracedPath[iIndex]->fillColor = BfsColor;
				bfsTracedPath[iIndex]->revealed = true;
				timer = 0.01f;
				iIndex++;
			}
			else
			{
				timer -= GetFrameTime();
			}
		}
	}
	else
	{
		if (timer <= 0)
		{
			CheckRevealed();
			timer = 0.01;
		}
		else
		{
			timer -= GetFrameTime();
		}
	}
	// go through the entire grid and draw each node
	for (int i = 0; i < grid.size(); i++)
		for (int j = 0; j < grid[i].size(); j++)
		{
			if (grid[i][j].step != -1 && grid[i][j].revealed)
			{
				grid[i][j].DrawPath();
			}
			grid[i][j].Draw();
		}
}

void AiSnake::CreateHotzones()
{
	for (int i = 0; i < numberOfPeaks; i++)
	{
		Node* currentNode = findAnUnblockedNode(grid);
		currentNode->hotzoneCenter = true;
		currentNode->weight = GetRandomValue(3, 7);
		int r = currentNode->row;
		int c = currentNode->col;
		for (int rad = currentNode->weight-2; rad >= 3; rad--)
		{
			for (int x = 0; x < rad; x++)
			{
				for (int y = 0; y < rad; y++)
				{
					int newRow = y + r - (rad / 2);
					int newCol = x + c - (rad / 2);
					std::cout << newRow << newCol << "\n";
					grid[newRow][newCol].fillColor = RED;
				}
			}
		}
		// (1+value+value)^2-however is used up = how many we have to fill in
		// add r, c to a grid
	}
}

void AiSnake::BFS(Node* start, Node* end)
{
	std::queue<Node*> openSet;
	openSet.push(start);
	start->visited = true;

	while (!openSet.empty())
	{
		Node* current = openSet.front();
		openSet.pop();

		if (current->atTheSameSpot(*end))
		{
			while (current != start)
			{
				bfsTracedPath.push_back(current);
				current = current->parent;
			}
			lookAtPathFound = true;
			std::reverse(bfsTracedPath.begin(), bfsTracedPath.end());

			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->visited = true;
				neighbor->parent = current;
				openSet.push(neighbor);
				neighbor->step = current->step + 1;
			}
		}
	}

	std::cout << "No path found from start to end." << std::endl;
}

void AiSnake::DJK(Node* start, Node* end)
{
	// if I was ti restart the app
	djkTracedPath.clear();
	for (auto& row : grid)
	{
		for (auto& node : row)
		{
			node.Reset();
		}
	}

	auto Compare = [](Node* a, Node* b)
		{
			return a->gCost > b->gCost;
		};

	priority_queue<Node*, vector<Node*>, decltype(Compare)> openSet(Compare);

	openSet.push(start);
	start->visited = true;
	start->step = 0;
	start->gCost = 0;

	while (!openSet.empty())
	{
		Node* current = openSet.top();
		openSet.pop();

		if (current->atTheSameSpot(*end))
		{
			while (current != start)
			{
				djkTracedPath.push_back(current);
				current = current->parent;
			}

			reverse(djkTracedPath.begin(), djkTracedPath.end());

			return;
		}

		for (Node* neighbor : GetNeighbors(current))
		{
			if (neighbor->visited || neighbor->blocked)
				continue;

			float tentaiveCost = current->gCost + 1;

			if (tentaiveCost < neighbor->gCost)
			{
				neighbor->gCost = tentaiveCost;
				neighbor->visited = true;
				neighbor->parent = current;
				openSet.push(neighbor);
			}
		}
	}

	std::cout << "No visable path for Djkstra" << std::endl;

}

void AiSnake::DFS(Node* start, Node* end)
{
	std::stack<Node*> openSet;
	openSet.push(start);
	start->visited = true;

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
			lookAtPathFound = true;
			std::reverse(bfsTracedPath.begin(), bfsTracedPath.end());
			return;
		}


		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->visited = true;
				neighbor->parent = current;
				openSet.push(neighbor);
				neighbor->step = current->step + 1;
			}
		}
	}

	std::cout << "No path found from start to end." << std::endl;
}

void AiSnake::CheckRevealed()
{
	for (int i = 0; i < grid.size(); i++)
		for (int j = 0; j < grid[i].size(); j++)
		{
			if (grid[i][j].step != -1)
			{
				grid[i][j].revealed = true;
				return;
			}
		}
}



std::vector<Node*> AiSnake::GetNeighbors(Node* node)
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