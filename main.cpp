#include "raylib.h"

constexpr int WIDTH = 1280;
constexpr int HEIGHT = 720;
constexpr float FOCAL_LENGTH = 640.0f;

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

    Sphere sphere({0, 0, 5}, 0.5f);

    while (!WindowShouldClose())
    {
        // Update game state
        float deltaTime = GetFrameTime();

        updateSphere(sphere, deltaTime);

        BeginDrawing();

        ClearBackground(BLACK);

        drawSphere(sphere);
        DrawFPS(10, 10);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}