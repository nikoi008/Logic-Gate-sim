#include <iostream>
#include <unordered_map>
#include <vector>

#include "raylib.h"
using namespace std;
#include <variant>

typedef struct
{
    bool held;
    Vector2 pos;
    Vector2 dimension;
    Rectangle highlightRec; // kinda confusing but we'll see
}MouseInteract;

MouseInteract mouseInteract(MouseInteract m)
{
    Vector2 gateBoundingBox;
    if (CheckCollisionPointRec(GetMousePosition(),(Rectangle){m.pos.x,m.pos.y,m.dimension.x,m.dimension.y}))
    {
        DrawRectangleLines(m.highlightRec.x,m.highlightRec.y ,m.highlightRec.width, m.highlightRec.height, RED);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            m.held = true;
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            m.held = false;
        }
        if (m.held)
        {
            m.pos.x = GetMouseX() - (m.dimension.x /2);
            m.pos.y = GetMouseY() - (m.dimension.y / 2); // so the rectangle is centered to mouse
        }
    }
    return m;
}
class INPUT
{
public:
    //Vector2 pos;
    bool state;
    string label;
    int output;
    //bool held;
    MouseInteract m;
    void draw()
    {
        Vector2 pos = m.pos;


        DrawText(label.c_str(),pos.x + 25,pos.y,50,BLACK);
        DrawRectangleLines(pos.x, pos.y, 50, 50, RED);
        DrawLine(pos.x + 75,pos.y + 25,pos.x + 50,pos.y + 25,BLACK);
    }
    void update()
    {
        m = mouseInteract(m);


    }
};
class AND_GATE
{
public:
    bool is_touched;
    int id;
    float x;
    float y;
    int input_1;
    int input_2;
    int output;


    void draw()
    {

        DrawLine(x - 20,y + 25,x,y + 25,BLACK);
        DrawLine( x - 20,y + 75,x,y + 75,BLACK);
        DrawRectangle(x, y, 50, 100, YELLOW);
        Vector2 center = { (float)(x + 50), (float)(y + 50) };
        DrawCircleSector(center, 50.0f, -90.0f, 90.0f, 32, YELLOW);
    }
    void update()
    {
        Rectangle rec = {};

      Vector2 gateBoundingBox;
        if (CheckCollisionPointRec(GetMousePosition(),(Rectangle){x,y,100,100}))
        {
            DrawRectangleLines(x, y, 100, 100, RED);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                is_touched = true;
            }
            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                is_touched = false;
            }
            if (is_touched)
            {
                x = GetMouseX() - 50;
                y = GetMouseY() - 50;
            }
        }

    }
};

using component = std::variant<INPUT,AND_GATE>;
unordered_map<int,component> circuit ={};


int main() {
    InitWindow(800,600,"tset");
    AND_GATE a;
    INPUT l;
    l.m.pos = (Vector2){200,200};
    l.label = "1";
    a.x = 100;
    a.y = 100;
    while (1)
    {
        if (IsKeyReleased(KEY_ESCAPE))
        {
            return 0;
        }
        BeginDrawing();
        ClearBackground(WHITE);
        a.draw();
        l.draw();
        a.update();
        l.update();
        //DrawText("Hello",100,100,32,BLACK);
        EndDrawing();
        //cout << "Hello World!";

    //return 0;
    }
}