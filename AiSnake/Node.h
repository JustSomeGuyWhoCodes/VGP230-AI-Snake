#include "raylib.h"
#include <string>
#include <float.h>

using namespace std;




// 3 things
// introduce the weight ofd the nodes (similiar to the heat map) or randomly (so they are not one)
// introduce some kind of weight associated to everyone, some steps are more heavy than others

// 2, build it into dystsra, the tentatic cost???

// 3rd,introduce new algorithm using the fCost, the AStar one



struct Node
{
    int row, col;
    Vector2 position;
    float size; // NODE_SIZE x NODE_SIZE
    Color outlineColor = GRAY;
    Color fillColor = DARKGRAY; // default for all blocked nodes
    bool blocked = false;
    bool startEnd = false;
    Node* parent = nullptr; // the node that led to this node in the path finding
    int step = -1;

    bool visited = false; // whether we have visited this node in this current path finding or not

    // ground cost
    float gCost = FLT_MAX;
    float hCost = FLT_MAX; // heuristic cost
    float fCost = FLT_MAX; // the above to added together

    int weight = 1; // the normal weight of every default  block


    std::string text = "";

    // row, col, position, size
    Node(int r, int c, Vector2 pos, float s)
    {
        row = r;
        col = c;
        position = pos;
        size = s;
    }



    void DrawPath()
    {
        DrawRectangle(position.x, position.y, size, size, fillColor);
    }


    void Draw()
    {
        if (blocked || startEnd)
        {
            DrawRectangle(position.x, position.y, size, size, fillColor);
        }
        else
        {
            Color terrainColor = { 255, 255, 255, 255 };

            switch (weight)
            {
            case 1:
                break;

            case 2:
                terrainColor = { 255, 204, 204, 255 };
                break;

            case 3:
                terrainColor = { 255, 153, 153, 255 };
                break;

            case 4:
                terrainColor = { 255, 85, 85, 255 };
                break;

            case 5:
                terrainColor = { 204, 0, 0, 255 };
                break;
            }

            DrawRectangle(position.x, position.y, size, size, terrainColor);
        }

        DrawRectangleLines(position.x, position.y, size, size, outlineColor);





        int textHeight = 20; // Font Size ~ Text Height
        int textWidth = MeasureText(text.c_str(), textHeight); // text width

        DrawText(text.c_str(),
            position.x + size / 2 - textWidth / 2,
            position.y + size / 2 - textHeight / 2,
            textHeight,
            BLACK);
    }


    void Reset() // a reset for a single node
    {
        gCost = FLT_MAX;
        hCost = FLT_MAX;
        fCost = FLT_MAX;
        step = -1;
        parent = nullptr;
        visited = false;
        if (!startEnd)
        {
            text = "";
        }
    }



    bool AtTheSameSpot(const Node& other) const
    {
        return this->row == other.row && this->col == other.col;
    }
    

};