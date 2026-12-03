#include "raylib.h"
#include <string>

struct Node
{
    int row, col;
    Vector2 position;
    float size; // NODE_SIZE x NODE_SIZE
    Color outlineColor = GRAY;
    Color fillColor = DARKGRAY; // default for all blocked nodes
    bool blocked = false;
    bool hotzoneCenter = false;
    float weight = 0.0f;
    bool startEnd = false;
    Node* parent = nullptr; // the node that led to this node in the path finding
    int step = -1;

    float gCost = FLT_MAX;
    float hCost = FLT_MAX;
    float fCost = FLT_MAX;

    bool visited = false; // whether we have visited this node in this current path finding or not
    bool revealed = false;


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
        DrawNumber();
    }

    void Reset()
    {
        gCost = FLT_MAX;
        step = -1;
        parent = nullptr;
        visited = false;
        text = "";
    }

    bool atTheSameSpot(const Node& other) const
    {
        return this->row == other.row && this->col == other.col;
    }

    void DrawNumber()
    {
        DrawText(std::to_string(step).c_str(), position.x, position.y, 15, BLACK);
    }


    void Draw()
    {
        if (blocked || startEnd)
            DrawRectangle(position.x, position.y, size, size, fillColor);
        
        DrawRectangleLines(position.x, position.y, size, size, outlineColor);

        if (!startEnd && step != -1)
        {
            DrawText(std::to_string(step).c_str(), position.x, position.y,15, BLACK );
        }

        int textHeight = 20; // Font Size ~ Text Height
        int textWidth = MeasureText(text.c_str(), textHeight); // text width

        DrawText(text.c_str(),
            position.x + size / 2 - textWidth / 2,
            position.y + size / 2 - textHeight / 2,
            textHeight,
            BLACK);
    }
};