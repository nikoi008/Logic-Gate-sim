#include <iostream>
#include <unordered_map>
#include <vector>

#include "raylib.h"
using namespace std;
#include <variant>

typedef enum
{
    UNCONNECTED = 0,
    AND_INPUT_0,
    AND_INPUT_1,
    AND_OUTPUT_0,
    LABEL_OUTPUT_0
}Connector;

typedef struct
{
    bool held;
    Vector2 pos;
    Vector2 dimension;
    Rectangle highlightRec; // kinda confusing but we'll see
    Rectangle connectorDimensions[3]; // each gate will have maximum 3, if .x is -1 then it is ignored
    Connector connectorTypes[3]; //unconnected is nothing
}MouseInteract;



typedef struct
{
    int parentIdConnector;

}globalMouseState;

void mouseInteract(MouseInteract *m)
{
    m->highlightRec = {m->pos.x -5,m->pos.y -5,m->highlightRec.width,m->highlightRec.height};
    int mouseX = GetMouseX();
    int mouseY = GetMouseY();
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
            m->pos.x = mouseX - (m->dimension.x /2);
            m->pos.y = mouseY - (m->dimension.y / 2); // so the rectangle is centered to mouse
        }
    }

    for (int i = 0; i < 3; i++)
    {
        if (m->connectorDimensions[i].x == -1) continue;
        if (CheckCollisionPointRec(GetMousePosition(),m->connectorDimensions[i]))
        {
            DrawRectangleRec(m->connectorDimensions[i],RED);
        }
    }
    //return m;
}

typedef struct
{
    Connector c0;
    int parent_c0_id;

    Connector c1;
    int parent_c1_id;
}ConnectorLogic;
bool wireInteract(MouseInteract *m)
{

}
class INPUT
{
public:
    //Vector2 pos;
    bool state;
    string label;
    Connector output;
    //bool held;
    MouseInteract m;

    void init(Vector2 pos)
    {
        m.pos = pos;
        m.held = false;
        m.highlightRec = {m.pos.x -5,m.pos.y -5,60,60};
        m.dimension = {50,50};
        output = UNCONNECTED;
        m.connectorDimensions[0] = (Rectangle){pos.x + 50, pos.y + 12.5f,25,25};
        m.connectorDimensions[1].x = -1;
        m.connectorDimensions[2].x = -1;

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
    Connector input_1;
    Connector input_2;
    Connector output;
    void init(Vector2 pos)
    {
        m.pos = pos;
        m.held = false;
        m.highlightRec = {m.pos.x,m.pos.y,110,110};
        m.dimension = {100,100};
        output = UNCONNECTED;
        input_1 = UNCONNECTED;
        input_2 = UNCONNECTED;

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
vector<component> circuit ={};

void add_and()
{
    AND_GATE a;
    a.init(Vector2{100,100});
    circuit.push_back(a);
}

void add_label()
{
    INPUT l;
    l.init(Vector2{100,100});
    circuit.push_back(l);

}

void draw_circuit()
{
    for (auto& component : circuit)
    {
        std::visit([](auto& c)
        {
            c.draw();
        }, component);
    }
}

void update_circuit()
{
    for (auto& component : circuit)
    {
        std::visit([](auto& c)
        {
            c.update();
        }, component);
    }
}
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
        if (IsKeyReleased(KEY_A))
        {
            add_and();
        }
        if (IsKeyReleased(KEY_L))
        {
            add_label();
        }
        BeginDrawing();
        ClearBackground(WHITE);

        update_circuit();
        draw_circuit();

        EndDrawing();
        

    //return 0;
    }
}