#include <vector>
#include "Node.h"


/*
	Print the step on each node
	Then expand to DFS
	Animate the tracd path
*/

using namespace std;

class AiSnake
{
public:

#define ROWS 20 // 17
#define COLS 40 // 26
#define NODE_SIZE 40

	vector<vector<Node>> grid; // 2D vector of Nodes

	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation


	std::vector<Node*> GetNeighbors(Node* node);

	Node* start;
	Node* end;

	void BFS(Node* start, Node* end);
	std::vector<Node*> bfsTracedPath; // the path that BFS found
	Color BfsColor = Color{ 220, 0, 0, 255 };

	void DJK(Node* start, Node* end);
	std::vector<Node*> djkTracedPath;
	Color djkColor = Color{ 0, 220, 0, 255 };

	// expands in all direction without a head
	// expands all at once

	void DFS(Node* start, Node* end);
	void CheckRevealed();
	void CreateHotzones();

	// DFS
	// Branches out one branch at a time
	// stack

	float timer = 0.5;
	int iIndex = 0;
	bool lookAtPathFound = false;
	int numberOfPeaks = 5;
};