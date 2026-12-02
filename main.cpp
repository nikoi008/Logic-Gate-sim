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

void mouseInteract(MouseInteract *m)
{
    m->highlightRec = {m->pos.x -5,m->pos.y -5,m->highlightRec.width,m->highlightRec.height};
    Vector2 gateBoundingBox;
    if (CheckCollisionPointRec(GetMousePosition(),(Rectangle){m->pos.x,m->pos.y,m->dimension.x,m->dimension.y}))
    {
        DrawRectangleLines(m->highlightRec.x,m->highlightRec.y ,m->highlightRec.width, m->highlightRec.height, RED);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            m->held = true;
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            m->held = false;
        }
        if (m->held)
        {
            m->pos.x = GetMouseX() - (m->dimension.x /2);
            m->pos.y = GetMouseY() - (m->dimension.y / 2); // so the rectangle is centered to mouse
        }
    }
    //return m;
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

    void init(Vector2 pos)
    {
        m.pos = pos;
        m.held = false;
        m.highlightRec = {m.pos.x -5,m.pos.y -5,60,60};
        m.dimension = {50,50};

    }
    void draw()
    {
        Vector2 pos = m.pos;


        DrawText(label.c_str(),pos.x + 25,pos.y,50,BLACK);
        DrawRectangleLines(pos.x, pos.y, 50, 50, RED);
        DrawLine(pos.x + 75,pos.y + 25,pos.x + 50,pos.y + 25,BLACK);
    }
    void update()
    {

        mouseInteract(&m);


    }
};
class AND_GATE
{
public:
    int id;
    MouseInteract m;
    int input_1;
    int input_2;
    int output;
    void init(Vector2 pos)
    {
        m.pos = pos;
        m.held = false;
        m.highlightRec = {m.pos.x,m.pos.y,100,100};
        m.dimension = {100,100};

    }

    void draw()
    {
        Vector2 pos = m.pos;
        DrawLine(pos.x - 20,pos.y + 25,pos.x,pos.y + 25,BLACK);
        DrawLine( pos.x - 20,pos.y + 75,pos.x,pos.y + 75,BLACK);
        DrawRectangle(pos.x, pos.y, 50, 100, YELLOW);
        Vector2 center = { (float)(pos.x + 50), (float)(pos.y + 50) };
        DrawCircleSector(center, 50.0f, -90.0f, 90.0f, 32, YELLOW);
    }
    void update()
    {

        mouseInteract(&m);
    }
};

using component = std::variant<INPUT,AND_GATE>;
unordered_map<int,component> circuit ={};


int main() {
    InitWindow(800,600,"tset");
    AND_GATE a;
    INPUT l;
    l.init((Vector2){200,200});
    l.label = "1";
    a.init((Vector2){100,100});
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