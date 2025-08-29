#include <raylib.h>
#include <math.h>
#include <stdlib.h>
#include <rlgl.h>
#include <raymath.h>

#define SCREENWIDTH 1920
#define SCREENHEIGHT 1080

Vector2 gridOrigin;


void initFirstHex()
{
    float rad = 12.0f; //radius of hex (midpoint to corner)
    // top left is 0, 0
    gridOrigin = (Vector2){rad, sqrtf(3.0f)/2.0f * rad};
}
Vector2 getHexMidpoint(int row, int col)
{
    float rad = 12.0f;
    float x = gridOrigin.x + col * (1.5f * rad);
    float y = gridOrigin.y + row * (sqrtf(3.0f) * rad);
    // stagger odd columns
    if (col % 2 != 0) {
        y += (sqrtf(3.0f) / 2.0f) * rad;
    }
    return (Vector2){x, y};
}

void drawHexGrid(Camera2D camera)
{// 160 hexagons across is 12 radius for each hexagon
    float rad = 12.0f;
    // get bounds from screen FIX: MAYBE ADD 6.0f AS PADDING TO DRAW PARTIAL HEXES
    Vector2 topLeft = GetScreenToWorld2D((Vector2){0, 0}, camera);
    Vector2 bottomRight = GetScreenToWorld2D((Vector2){SCREENWIDTH, SCREENHEIGHT}, camera);
    // set bounds for where to draw grid +-1 for padding to draw partial hexes
    int minCol = (int)floor(topLeft.x / (1.5f * rad)) - 1;
    int maxCol = (int)ceil(bottomRight.x / (1.5f * rad)) + 1;
    int minRow = (int)floor(topLeft.y / (sqrtf(3.0f) * rad)) - 1;
    int maxRow = (int)ceil(bottomRight.y / (sqrtf(3.0f) * rad)) + 1;
    // draw hexes within bounds
    for (int col = minCol; col <= maxCol; col++) {
        for (int row = minRow; row <= maxRow; row++) {
            Vector2 mid = getHexMidpoint(row, col);

            if (mid.x >= topLeft.x - rad && mid.x <= bottomRight.x + rad &&
                mid.y >= topLeft.y - rad && mid.y <= bottomRight.y + rad) {
                DrawPolyLines(mid, 6, rad, 0, BLACK);
            }
        }
    }
}

int main()
{
    // make a window
    InitWindow(SCREENWIDTH, SCREENHEIGHT, "circuitSim");
    SetExitKey(KEY_NULL); // disables pressing ESC to close the window

    // make a camera in a 2D space
    Camera2D camera = { 0 };
    camera.target = (Vector2){ 0.0f, 0.0f };
    camera.offset = (Vector2){ SCREENWIDTH/2.0f, SCREENHEIGHT/2.0f }; // center of screen
    camera.zoom = 1.0f;
    
    SetTargetFPS(120);

    initFirstHex(); // get grid origin (top left)

    Color c = {140, 137, 129, 255}; // background colour

    // main loop
    while(!WindowShouldClose())
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            Vector2 delta = GetMouseDelta();
            delta = Vector2Scale(delta, -1.0f/camera.zoom);
            camera.target = Vector2Add(camera.target, delta);
        }
        // draw
        BeginDrawing();
            ClearBackground(c);
            BeginMode2D(camera);
                drawHexGrid(camera); // draw grid on top of canvas

            EndMode2D();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}