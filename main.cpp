#include "raylib.h"
#include <cmath>
#include <algorithm>

constexpr int WIDTH = 1280;
constexpr int HEIGHT = 720;
constexpr float FOCAL_LENGTH = 640.0f;
constexpr float NEAR_PLANE = 0.5f;

struct GameCamera
{
    Vector3 position;

};

constexpr GameCamera camera = {{0, 0, 0}};

struct Sphere 
{
    Vector3 center;
    float radius;

    Sphere(Vector3 center, float radius)
    {
        this->center = center;
        this->radius = radius;
    }
};

struct Tile
{
    Vector3 vertices[4];

};



Vector2 project(const Vector3& point)
{
    float x = point.x - camera.position.x;
    float y = point.y - camera.position.y;
    float z = point.z - camera.position.z;

    float scale = FOCAL_LENGTH / z;
    return
    {
        WIDTH/2.0f + x * scale,
        HEIGHT/2.0f - y * scale 
    };
}

void drawTile(const Tile& tile, Color color)
{
    Vector2 projVert[4];
    for (int i  = 0; i < 4; i++)
    {
        projVert[i] = project(tile.vertices[i]);
    }
    DrawTriangle(projVert[0], projVert[1], projVert[2], color);
    DrawTriangle(projVert[0], projVert[2], projVert[3], color);

}

void drawRoad(int row, int col, float tileSize, float offset)
{
    float x = 0;
    float y = -1;
    float z = 1.5f;

    float xWidth = col*tileSize;

    offset = std::fmod(offset, 2*tileSize);

    for (int i = 0; i < row; i++)
    {
        for (int j = 0;  j < col; j++)
        {
            float xStart = x - xWidth/2 + tileSize*j;
            float zStart = z + tileSize*i - offset;
            float zEnd = zStart+tileSize;
            if (zEnd <= NEAR_PLANE)
                continue;
            
            zStart = std::max(zStart, NEAR_PLANE);
            
            Tile tile({{xStart, y, zStart}, {xStart+tileSize, y, zStart}, {xStart+tileSize, y, zStart+tileSize}, {xStart, y, zStart+tileSize}});
            if ((i+j)%2 == 0)
            {
                drawTile(tile, WHITE);
            }
            else
            {
                drawTile(tile, SKYBLUE);
            }
        }
    }
}

void drawSphere(const Sphere& sphere)
{
    float z = sphere.center.z - camera.position.z;
    if (z < 0.1f)
        return;

    float R = FOCAL_LENGTH * sphere.radius/z;
    Vector2 center = project(sphere.center);
    DrawCircleV(center, R, RED);
}

void updateSphere(Sphere& sphere, float deltaTime)
{
    constexpr float speed = 3.0f;

    if (IsKeyDown(KEY_W))
    {
        sphere.center.z += speed * deltaTime;
    }
    if(IsKeyDown(KEY_S))
    {        
        sphere.center.z -= speed * deltaTime;
    }
    if (IsKeyDown(KEY_A))
    {
        sphere.center.x -= speed * deltaTime;
    }
    if(IsKeyDown(KEY_D))
    {        
        sphere.center.x += speed * deltaTime;
    }
    if (IsKeyDown(KEY_SPACE))
    {
        sphere.center.y += speed * deltaTime;
    }
    if(IsKeyDown(KEY_LEFT_SHIFT))
    {        
        sphere.center.y -= speed * deltaTime;
    }

}

int main()
{
    

    InitWindow(WIDTH, HEIGHT, "Skydreams");

    SetTargetFPS(60);

    float offset = 0.0f;
    float roadSpeed = 5.0f;

    Sphere sphere({0, -0.5f, 5}, 0.5f);
    //Tile tile({{-1, -1, 3}, { 1, -1, 3}, { 1, -1, 5}, {-1, -1, 5}});

    while (!WindowShouldClose())
    {
        // Update game state
        float deltaTime = GetFrameTime();

        offset += roadSpeed*deltaTime;

        updateSphere(sphere, deltaTime);

        BeginDrawing();

        ClearBackground(BLACK);

        //drawTile(tile);
        drawRoad(300, 6, 1, offset);
        drawSphere(sphere);
        DrawFPS(10, 10);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}