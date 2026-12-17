#include <vector>
#include "Node.h"


/*
	Print the step on each node-------- 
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
#define HOTZONE_COUNT 5
#define HOTZONE_RADIUS 3

	vector<vector<Node>> grid; // 2D vector of Nodes

	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation


	std::vector<Node*> GetNeighbors (Node* node);

	Node* start;
	Node* end;

	void BFS (Node* start, Node* end);
	void DFS(Node* start, Node* end);
	std::vector<Node*> bfsTracedPath; // the path that BFS found
	Color BfsColor = Color{ 0, 180, 216, 255 }; // a kinda of blue, like cyan


	void DJK(Node* start, Node* end);
	std::vector<Node*> djkTracedPath; // the path that BFS found
	Color djkColor = Color{ 255, 165, 0, 100 }; // like an orange kind of color


	void AStar(Node* start, Node* end);
	std::vector<Node*> aStarTracedPath;
	Color aStarColor = Color{ 160, 32, 240, 100 }; // a kind of purple color
	
	int frameCounter = 0;
	int currentStep = 0;

	void GenerateHotzone(int peakRow, int peakCol);
	bool IsOutsideGrid(int row, int col);


};