#include "raylib.h"
#include <math.h>
#include <stdio.h>

typedef struct Car {
    Vector2 position;
    float rotation;
    float speed;
} Car;

// zamiin pixel yag har uu?
bool IsOnRoad(Vector2 position, Color *pixels, int width, int height) {
    int x = (int)position.x;
    int y = (int)position.y;

    if (x < 0 || x >= width || y < 0 || y >= height) return false;

    Color pixel = pixels[y * width + x];
    // Return true if pixel is black (road)
    return (pixel.r < 150 && pixel.g < 150 && pixel.b < 150);
}

int main(void) {
    const int screenWidth = 1300;
    const int screenHeight = 1300;

    InitWindow(screenWidth, screenHeight, "Top-Down Circuit Racer");
    SetTargetFPS(60);

    // zogsooliin coordinate
    Rectangle parkingSpot = { 240, 290, 40, 20 };

    bool parked = false; // yag parkalsan uu

    // Load track and collision maps
    Texture2D track = LoadTexture("parking.jpg");       // delgetsleh visual zurag
    Image collisionImage = LoadImage("collision.jpg");   
    Color *collisionPixels = LoadImageColors(collisionImage);

    Texture2D carTexture = LoadTexture("car.png");

    Car car = { (Vector2){ 250, 350 }, 0.0f, 0.0f };

    Rectangle restartButton = { 10, 100, 150, 40 };


    const float acceleration = 0.2f;
    const float friction = 0.05f;
    const float maxSpeed = 2.0f;
    const float turnSpeed = 4.0f;

    float scale = 0.1f;
    float mapScale = 2.0f;
    

    Camera2D camera = { 0 };
    camera.target = car.position;
    camera.offset = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 2.0f;

    float rotationOffset = -270.f;

    while (!WindowShouldClose()) {
        Vector2 oldPosition = car.position;

        // uragshaa hoishoo
        if (IsKeyDown(KEY_UP)) {
            car.speed += acceleration;
            if (car.speed > maxSpeed) car.speed = maxSpeed;
        } else if (IsKeyDown(KEY_DOWN)) {
            car.speed -= acceleration;
            if (car.speed < -maxSpeed / 2) car.speed = -maxSpeed / 2;
        } else {
            if (car.speed > 0) car.speed -= friction;
            if (car.speed < 0) car.speed += friction;
            if (fabs(car.speed) < friction) car.speed = 0;
        }

        // ergelt
        if (IsKeyDown(KEY_LEFT))
            car.rotation -= turnSpeed * (car.speed != 0 ? (car.speed / maxSpeed) : 0);
        if (IsKeyDown(KEY_RIGHT))
            car.rotation += turnSpeed * (car.speed != 0 ? (car.speed / maxSpeed) : 0);

        //restart R dar
        if (IsKeyPressed(KEY_R)) {
            car.position = (Vector2){ 250, 350 };
            car.rotation = 0.0f;
            car.speed = 0.0f;
            parked = false;
        }


        // ergeltiig radian bolgood bairhsil uurhcilnu
        car.position.x += cosf(car.rotation * DEG2RAD) * car.speed;
        car.position.y += sinf(car.rotation * DEG2RAD) * car.speed;

        // murgusun esehiig shalgah (zam n har)
       Vector2 collisionPos = { car.position.x / mapScale, car.position.y / mapScale };
        if (!IsOnRoad(collisionPos, collisionPixels, collisionImage.width, collisionImage.height)) {
            car.speed = 0;
            car.position = oldPosition; 
        }

        //Car collision rectangle (scaled)
        Rectangle playerCar = {
            car.position.x - (carTexture.width * scale / 2),
            car.position.y - (carTexture.height * scale / 2),
            carTexture.width * scale,
            carTexture.height * scale
        };

        // mashin durvuljind orson uu?
        if (CheckCollisionRecs(playerCar, (Rectangle){
            parkingSpot.x * mapScale,
            parkingSpot.y * mapScale,
            parkingSpot.width * mapScale,
            parkingSpot.height * mapScale
        })) {
            parked = true;
            car.speed = 0;  // parkalval zogsono
        } else {
            parked = false;
        }

        camera.target = car.position;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode2D(camera);

        // zamaa 
        DrawTextureEx(track, (Vector2){0, 0}, 0.0f, mapScale, WHITE);

        // haana tavih gazraa bichij
        Rectangle scaledParkingSpot = {
            parkingSpot.x * mapScale,
            parkingSpot.y * mapScale,
            parkingSpot.width * mapScale,
            parkingSpot.height * mapScale
        };
        DrawRectangleRec(scaledParkingSpot, (Color){0, 255, 0, 120});   // translucent green fill
        DrawRectangleLinesEx(scaledParkingSpot, 3, RED);                // red border

        // Draw car
        DrawTexturePro(
            carTexture,
            (Rectangle){ 0, 0, (float)carTexture.width, (float)carTexture.height },
            playerCar,
            (Vector2){ playerCar.width / 2, playerCar.height / 2 },
            car.rotation + rotationOffset,
            WHITE
        );

        EndMode2D();

        // message
        if (!parked) {
            DrawText("YOU NEED TO PARK HERE", 10, 10, 30, RED);
        } else {
            DrawText("PARKING COMPLETED!", 10, 10, 40, BLACK);
        }

        DrawText("Press [R] to Restart", 10, 50, 20, DARKGRAY);


        EndDrawing();
    }

    // Cleanup
    UnloadImageColors(collisionPixels);
    UnloadImage(collisionImage);
    UnloadTexture(track);
    UnloadTexture(carTexture);

    CloseWindow();
    return 0;
}
