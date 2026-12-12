#include <iostream>
#include <unordered_map>
#include <vector>

#include "raylib.h"
using namespace std;
#include <variant>
#include "raylib.h"

typedef enum
{
    UNCONNECTED = 0,
    AND_INPUT_0,
    AND_INPUT_1,
    AND_OUTPUT_0,
    LABEL_OUTPUT_0,
    OR_INPUT_0,
    OR_INPUT_1,
    OR_OUTPUT_0
} Connector;


typedef struct
{
    bool clicked0;
    int parentIdConnector0;
    Connector c0;

    bool clicked1;
    int parentIdConnector1;
    Connector c1;
} globalMouseState;

static const char* connector_to_str(Connector c)
{
    switch (c)
    {
    case UNCONNECTED: return "UNCONNECTED";
    case AND_INPUT_0: return "AND_INPUT_0";
    case AND_INPUT_1: return "AND_INPUT_1";
    case AND_OUTPUT_0: return "AND_OUTPUT_0";
    case LABEL_OUTPUT_0: return "LABEL_OUTPUT_0";
    case OR_INPUT_0: return "OR_INPUT_0";
    case OR_INPUT_1: return "OR_INPUT_1";
    case OR_OUTPUT_0: return "OR_OUTPUT_0";

    default: return "UNKNOWN";
    }
}

void draw_global_mouse_state(const globalMouseState* state)
{
    if (!state) return;

    int x = 10;
    int y = 10;
    int fontSize = 16;
    int lineHeight = 20;


    DrawRectangle(x - 5, y - 5, 290, (lineHeight * 7) + 10, Fade(BLACK, 0.75f));
    DrawRectangleLines(x - 5, y - 5, 290, (lineHeight * 7) + 10, DARKGRAY);

    DrawText("globalMouseState", x, y, fontSize, YELLOW);
    y += lineHeight;

    DrawText(TextFormat("clicked0: %s", state->clicked0 ? "true" : "false"), x, y, fontSize,
             state->clicked0 ? GREEN : LIGHTGRAY);
    y += lineHeight;

    DrawText(TextFormat("parentId0: %d", state->parentIdConnector0), x, y, fontSize, RAYWHITE);
    y += lineHeight;

    DrawText(TextFormat("c0: %s", connector_to_str(state->c0)), x, y, fontSize, SKYBLUE);
    y += lineHeight;

    DrawText(TextFormat("clicked1: %s", state->clicked1 ? "true" : "false"), x, y, fontSize,
             state->clicked1 ? GREEN : LIGHTGRAY);
    y += lineHeight;

    DrawText(TextFormat("parentId1: %d", state->parentIdConnector1), x, y, fontSize, RAYWHITE);
    y += lineHeight;

    DrawText(TextFormat("c1: %s", connector_to_str(state->c1)), x, y, fontSize, SKYBLUE);
}
// ai generated debug text

typedef struct
{
    bool held;
    Vector2 pos;
    Vector2 dimension;
    Rectangle highlightRec; // kinda confusing but we'll see
    Rectangle connectorDimensions[3]; // each gate will have maximum 3, if .x is -1 then it is ignored
    Connector connectorTypes[3]; //unconnected is nothing
} MouseInteract;


globalMouseState global_mouse_state;

void addWire(MouseInteract m);
void mouseInteract(MouseInteract* m, int componentId)
{
    m->highlightRec = {m->pos.x - 5, m->pos.y - 5, m->highlightRec.width, m->highlightRec.height};
    int mouseX = GetMouseX();
    int mouseY = GetMouseY();
    Vector2 gateBoundingBox;
    if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){m->pos.x, m->pos.y, m->dimension.x, m->dimension.y}))
    {
        DrawRectangleLines(m->highlightRec.x, m->highlightRec.y, m->highlightRec.width, m->highlightRec.height, RED);
        DrawText(TextFormat("Component ID %d Connector",componentId),m->highlightRec.x, m->highlightRec.y - 20, 10, BLACK);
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
            m->pos.x = mouseX - (m->dimension.x / 2);
            m->pos.y = mouseY - (m->dimension.y / 2); // so the rectangle is centered to mouse
            m->pos.y = mouseY - (m->dimension.y / 2); // so the rectangle is centered to mouse
        }
    }


    for (int i = 0; i < 3; i++)
    {
        DrawRectangleRec(m->connectorDimensions[i],GREEN);
        if (m->connectorDimensions[i].x == -1) continue;

        if (m->connectorTypes[i] != UNCONNECTED)
        {
            DrawRectangleRec(m->connectorDimensions[i],ORANGE);
        }
        if (CheckCollisionPointRec(GetMousePosition(), m->connectorDimensions[i]))
        {
            DrawRectangleRec(m->connectorDimensions[i],RED);
            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                if (m->connectorTypes[i] != UNCONNECTED)
                {
                    switch (global_mouse_state.clicked0)
                    {
                    case (true): //a wire is connected
                        {

                            if (global_mouse_state.c0 == m->connectorTypes[i] && global_mouse_state.parentIdConnector0
                                == componentId)
                            {
                                //if the user clicked the same wire twice disconnect
                                global_mouse_state.clicked0 = false;
                                global_mouse_state.c0 = UNCONNECTED;
                                global_mouse_state.parentIdConnector0 = -1;

                                
                            }
                            else
                            {
                                //user previously clicked different wire
                                global_mouse_state.clicked1 = true;
                                global_mouse_state.c1 = m->connectorTypes[i];
                                global_mouse_state.parentIdConnector1 = componentId;
                            }
                            break;
                        }

                    case (false): //user didnt click anything
                        {
                            global_mouse_state.clicked0 = true;
                            global_mouse_state.c0 = m->connectorTypes[i];
                            global_mouse_state.parentIdConnector0 = componentId;
                            break;
                        }
                    }
                }

                if (global_mouse_state.clicked0 == true && global_mouse_state.clicked1 == true)
                {
                    addWire(*m);
                    global_mouse_state.clicked0 = false;
                    global_mouse_state.clicked1 = false;
                    global_mouse_state.c0 = UNCONNECTED;
                    global_mouse_state.c1 = UNCONNECTED;
                    global_mouse_state.parentIdConnector0 = -1;
                    global_mouse_state.parentIdConnector1 = -1;
                }
            }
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
} ConnectorLogic;

bool wireInteract(MouseInteract* m)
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
    int id;
    int wireInputIds[2] = {-1,-1};
    void init(Vector2 pos)
    {
        m.pos = pos;
        m.held = false;
        m.highlightRec = {m.pos.x - 5, m.pos.y - 5, 60, 60};
        m.dimension = {50, 50};
        output = UNCONNECTED;
        m.connectorDimensions[0] = (Rectangle){pos.x + 50, pos.y + 12.5f, 25, 25};
        m.connectorDimensions[1].x = -1;
        m.connectorDimensions[2].x = -1;
        m.connectorTypes[0] = LABEL_OUTPUT_0;
        m.connectorTypes[1] = UNCONNECTED;
        m.connectorTypes[2] = UNCONNECTED;
    }

    void draw()
    {
        Vector2 pos = m.pos;


        DrawText(label.c_str(), pos.x + 25, pos.y, 50,BLACK);
        DrawRectangleLines(pos.x, pos.y, 50, 50, RED);
        DrawLine(pos.x + 75, pos.y + 25, pos.x + 50, pos.y + 25,BLACK);
    }

    void update()
    {
        m.connectorDimensions[0] = (Rectangle){m.pos.x + 50, m.pos.y + 12.5f, 25, 25};
        mouseInteract(&m, id);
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
    int wireInputIds[2] = {-1,-1};

    void init(Vector2 pos)
    {
        m.pos = pos;
        m.held = false;
        m.highlightRec = {m.pos.x, m.pos.y, 110, 110};
        m.dimension = {100, 100};

        m.connectorDimensions[0] = (Rectangle){pos.x - 20, pos.y + 25 - 12.5f, 20, 20};
        m.connectorDimensions[1] = (Rectangle){pos.x - 20, pos.y + 75 - 12.5f,20,20};
        m.connectorDimensions[2].x = -1;
        m.connectorTypes[0] = AND_INPUT_0;
        m.connectorTypes[1] = AND_INPUT_1;
        m.connectorTypes[2] = AND_OUTPUT_0;


        output = UNCONNECTED;
        input_1 = UNCONNECTED;
        input_2 = UNCONNECTED;
    }

    void draw()
    {
        Vector2 pos = m.pos;
        DrawLine(pos.x - 20, pos.y + 25, pos.x, pos.y + 25,BLACK);
        DrawLine(pos.x - 20, pos.y + 75, pos.x, pos.y + 75,BLACK);
        DrawLine(pos.x + 100, pos.y + 50, pos.x + 120, pos.y + 50, BLACK);

        DrawRectangle(pos.x, pos.y, 50, 100, YELLOW);
        Vector2 center = {(float)(pos.x + 50), (float)(pos.y + 50)};
        DrawCircleSector(center, 50.0f, -90.0f, 90.0f, 32, YELLOW);
    }

    void update()
    {

        m.connectorDimensions[0] = (Rectangle){m.pos.x - 20, m.pos.y + 25 - 12.5f, 20, 20};
        m.connectorDimensions[1] = (Rectangle){m.pos.x - 20, m.pos.y + 75 - 12.5f,20,20};
        m.connectorDimensions[2] = (Rectangle){m.pos.x +100, m.pos.y + 50 - 12.5f,20,20};
        mouseInteract(&m, id);
    }
};
#include <cmath>

class OR_GATE
{
public:
    int id;
    MouseInteract m;
    Connector input_1;
    Connector input_2;
    Connector output;
    int wireInputIds[2] = {-1,-1};
    void init(Vector2 pos)
    {
        m.pos = pos;
        m.held = false;
        m.highlightRec = {m.pos.x, m.pos.y, 110, 110};
        m.dimension = {100, 100};

        m.connectorDimensions[0] = (Rectangle){pos.x - 20, pos.y + 25 - 12.5f, 20, 20};
        m.connectorDimensions[1] = (Rectangle){pos.x - 20, pos.y + 75 - 12.5f,20,20};
        m.connectorDimensions[2].x = -1;
        m.connectorTypes[0] = OR_INPUT_0;
        m.connectorTypes[1] = OR_INPUT_1;
        m.connectorTypes[2] = OR_OUTPUT_0;


        output = UNCONNECTED;
        input_1 = UNCONNECTED;
        input_2 = UNCONNECTED;
    }

    void draw()
    {
        Vector2 pos = m.pos;
        DrawLine(pos.x - 20, pos.y + 25, pos.x, pos.y + 25,BLACK);
        DrawLine(pos.x - 20, pos.y + 75, pos.x, pos.y + 75,BLACK);
        DrawLine(pos.x + 100, pos.y + 50, pos.x + 120, pos.y + 50, BLACK);

        DrawRectangle(pos.x, pos.y, 50, 100, YELLOW);
        Vector2 center = {(float)(pos.x + 50), (float)(pos.y + 50)};
        DrawCircleSector(center, 50.0f, -90.0f, 90.0f, 32, GREEN); // todo draw it properly

    }
    void evaluate()
    {

    }
    void update()
    {

        m.connectorDimensions[0] = (Rectangle){m.pos.x - 20, m.pos.y + 25 - 12.5f, 20, 20};
        m.connectorDimensions[1] = (Rectangle){m.pos.x - 20, m.pos.y + 75 - 12.5f,20,20};
        m.connectorDimensions[2] = (Rectangle){m.pos.x +100, m.pos.y + 50 - 12.5f,20,20};
        mouseInteract(&m, id);
    }
};




using component = std::variant<INPUT, AND_GATE,OR_GATE>;
vector<component> circuit = {};

/*- Input → Input: Invalid
- Output → Output: Invalid
- Output → Input: Valid
- Input → Output: Invalid TODO VALIDATION YAYAYAAYAYYAAYYAAYAYYAYAYY
*/


bool isInput(Connector c)
{
    if (c == AND_INPUT_0 || c == AND_INPUT_1 || c == OR_INPUT_0 || c == OR_INPUT_1)
    {
        return true;
    }
    return false;
}

bool isOutput(Connector c)
{
    if (c == OR_OUTPUT_0 || c == AND_OUTPUT_0 || c == LABEL_OUTPUT_0 )
    {
        return true;
    }
    return false;
}
class wire
{
public:
    Connector side1;
    int parentIdSide1;
    Connector side2;
    int parentIdSide2;
    int id;
    void draw()
    {
        Vector2 sPos;
        Vector2 endPos;
        for (auto& component : circuit)
        {
            //literally no need to loop through but idk how to make it only check one component :D todo optimise
            std::visit([this, &sPos, &endPos](auto& c)
            {
                if (c.id == parentIdSide1 || c.id == parentIdSide2)
                {
                    for (int i = 0; i < 3; i++)
                    {
                        if (c.m.connectorTypes[i] == side1 && c.id == parentIdSide1)
                        {
                            sPos.x = c.m.connectorDimensions[i].x;
                            sPos.y = c.m.connectorDimensions[i].y;


                        }
                        else if (c.m.connectorTypes[i] == side2 && c.id == parentIdSide2)
                        {
                            endPos.x = c.m.connectorDimensions[i].x;
                            endPos.y = c.m.connectorDimensions[i].y;
                        }
                    }
                }
            }, component);
        }
        DrawLineBezier(sPos, endPos, 4.0f, BLUE);
    }
};
vector<wire> wires = {};
bool wire_uses_pin(const wire& w, int componentId, Connector c)
{
    bool onSide1 = w.parentIdSide1 == componentId && w.side1 == c;
    bool onSide2 = w.parentIdSide2 == componentId && w.side2 == c;

    return onSide1 || onSide2;
}

bool wireALreadyconnectedtosmthelse(wire existing,int targetId,Connector targetSide) {

    if (targetSide == UNCONNECTED) return false;

    return (existing.side1 == targetSide && existing.parentIdSide1 == targetId) || (existing.side2 == targetSide && existing.parentIdSide2 == targetId);

}
bool isInputAndOutput(Connector c1, Connector c2)
{
    if (
        (isInput(c1) && isOutput(c2))
        ||
        (isInput(c2) && isOutput(c1))
    ) {
        return true;
    }
    return false;

}
void addWire(MouseInteract m)
{
    wire w;
    w.side1 = global_mouse_state.c0;
    w.side2 = global_mouse_state.c1;
    w.parentIdSide1 = global_mouse_state.parentIdConnector0;
    w.parentIdSide2 = global_mouse_state.parentIdConnector1;
    if (!isInputAndOutput(w.side2,w.side1))// if it is not input and output then quit
    {
        return;
    }
    for (int i = 0; i < wires.size(); i++)
    {
        bool wireAlreadyExists = w.parentIdSide1 == wires[i].parentIdSide1 &&
            w.side1 == wires[i].side1 &&
            w.parentIdSide2 == wires[i].parentIdSide2 &&
            w.side2 == wires[i].side2;
        bool wireAlreadyExistsReversed = w.parentIdSide1 == wires[i].parentIdSide2 &&
            w.side1 == wires[i].side2 &&
            w.parentIdSide2 == wires[i].parentIdSide1 &&
            w.side2 == wires[i].side1;
        if ( wireAlreadyExists|| wireAlreadyExistsReversed)
        {
            printf("rejected for wire already existing");
            return;
        }
        //todo how to check if a wire has already been connected to something else?
        // a wire has - the side it is connected to and the id of the component it is connected to
        //if a wire sees that the side is already connected != UNCONNECTED AND the id == the id the wire is connecting to
        // then reject
        if (wireALreadyconnectedtosmthelse(wires[i],w.parentIdSide1,w.side1) ||
            wireALreadyconnectedtosmthelse(wires[i],w.parentIdSide2,w.side2))
        {
            printf("rejected component already connected to wire");
            return;
        }


        }

    std::visit([w](auto& component1, auto& component2)
    {
        if (component1.m.connectorTypes[0] != UNCONNECTED && component1.m.connectorTypes[1] != UNCONNECTED)
        {
            //bad way to check, better to just see if it's an input altogether
            if (component1.wireInputIds[0] != -1)
            {
                component1.wireInputIds[0] = w.
            }

            component1.wireInputIds[0] = w.parentIdSide2;

        }
    }, circuit[w.parentIdSide1],circuit[w.parentIdSide2]);

        w.id = std::size(wires);
        wires.push_back(w);

}

void add_and()
{
    AND_GATE a;
    a.init(Vector2{100, 100});
    a.id = std::size(circuit);
    circuit.push_back(a);
}

void add_or()
{
    OR_GATE a;
    a.init(Vector2{100, 100});
    a.id = std::size(circuit);
    circuit.push_back(a);
}
void add_label()
{
    INPUT l;
    l.init(Vector2{100, 100});
    l.id = std::size(circuit);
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

void draw_wires()
{
    for (int i = 0; i < wires.size(); i++)
    {
        wires[i].draw();
    }
}

void debug_print_wires() // ai generated debug text
{
    cout << "----- WIRES (" << wires.size() << ") -----" << endl;

    if (wires.empty())
    {
        cout << "No wires yet" << endl;
    }

    for (const wire& w : wires)
    {
        cout << "Wire " << w.id << ": "
             << "component " << w.parentIdSide1
             << " [" << connector_to_str(w.side1) << "]"
             << "  <-->  "
             << "component " << w.parentIdSide2
             << " [" << connector_to_str(w.side2) << "]"
             << endl;
    }
}
int main()
{
    InitWindow(800, 600, "tset");
    AND_GATE a;
    INPUT l;
    l.init((Vector2){200, 200});
    l.label = "1";
    a.init((Vector2){100, 100});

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
        if (IsKeyReleased(KEY_R))
        {
            add_or();
        }
        BeginDrawing();
        ClearBackground(WHITE);
        draw_global_mouse_state(&global_mouse_state);
        draw_circuit();
        draw_wires();
        update_circuit();
        system("CLS");
        debug_print_wires();
        EndDrawing();


        //return 0;
    }
}
