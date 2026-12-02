#include <iostream>
#include <vector>

#include "raylib.h"
using namespace std;
class INPUT
{
public:
    Vector2 pos;
    bool state;
    string label;
    int output;
    void draw()
    {

        DrawText(label.c_str(),pos.x,pos.y,32,BLACK);
    }
    void update()
    {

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
        DrawLine( x - (x - 80),y + 75,x,y + 75,BLACK);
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
                x = GetMouseX() - 50;
                y = GetMouseY() - 50;
            }
        }

    }
};
int main() {
    InitWindow(800,600,"tset");
    AND_GATE a;
    a.x = 100;
    a.y= 100;
    while (1)
    {
        if (IsKeyReleased(KEY_ESCAPE))
        {
            return 0;
        }
        BeginDrawing();
        ClearBackground(WHITE);
        a.draw();
        a.update();
        //DrawText("Hello",100,100,32,BLACK);
        EndDrawing();
        //cout << "Hello World!";

    //return 0;
    }
}