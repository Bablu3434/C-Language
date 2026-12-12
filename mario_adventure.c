
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_W 960
#define SCREEN_H 600
#define MAX_PLATFORMS 20
#define MAX_COINS 15
#define MAX_ENEMIES 8

typedef struct {
    Rectangle rect;
} Platform;

typedef struct {
    Vector2 pos;
    bool collected;
} Coin;

typedef struct {
    Rectangle rect;
    float minX, maxX;
    float speed;
    int direction;
    bool active;
} Enemy;

typedef struct {
    Rectangle rect;
    float speedY;
    bool grounded;
} Player;

Player player;
Platform platforms[MAX_PLATFORMS];
Coin coins[MAX_COINS];
Enemy enemies[MAX_ENEMIES];

int platformCount, coinCount, enemyCount;
int score = 0;
int lives = 3;
int level = 1;

bool gameOver = false;
bool gameWon = false;

Camera2D camera = { 0 };

// Reset player
void ResetPlayer(void)
{
    player.rect = (Rectangle){ 60, 450, 32, 42 };
    player.speedY = 0;
    player.grounded = false;
}

// Add platform
void AddPlatform(float x, float y, float w, float h)
{
    if (platformCount < MAX_PLATFORMS)
    {
        platforms[platformCount++].rect =
            (Rectangle){ x, y, w, h };
    }
}

// Add coin
void AddCoin(float x, float y)
{
    if (coinCount < MAX_COINS)
    {
        coins[coinCount].pos = (Vector2){ x, y };
        coins[coinCount].collected = false;
        coinCount++;
    }
}

// Add enemy
void AddEnemy(float x, float y, float minX, float maxX)
{
    if (enemyCount < MAX_ENEMIES)
    {
        enemies[enemyCount++] = (Enemy){
            { x, y, 30, 30 },
            minX, maxX, 2.0f, 1, true
        };
    }
}

// Create levels
void LoadLevel(int n)
{
    int i;

    platformCount = 0;
    coinCount = 0;
    enemyCount = 0;

    // Ground
    AddPlatform(0, 550, 1800, 50);

    if (n == 1)
    {
        AddPlatform(180, 460, 150, 20);
        AddPlatform(400, 390, 150, 20);
        AddPlatform(650, 460, 150, 20);
        AddPlatform(900, 390, 150, 20);
        AddPlatform(1150, 460, 150, 20);
        AddPlatform(1400, 400, 150, 20);

        AddEnemy(450, 360, 400, 520);
        AddEnemy(1200, 520, 1150, 1350);

        AddCoin(220, 420);
        AddCoin(270, 420);
        AddCoin(450, 350);
        AddCoin(700, 420);
        AddCoin(950, 350);
        AddCoin(1200, 420);
        AddCoin(1450, 360);
    }
    else
    {
        AddPlatform(150, 450, 130, 20);
        AddPlatform(350, 370, 130, 20);
        AddPlatform(550, 290, 130, 20);
        AddPlatform(800, 380, 150, 20);
        AddPlatform(1050, 300, 150, 20);
        AddPlatform(1300, 400, 160, 20);
        AddPlatform(1550, 350, 140, 20);

        AddEnemy(380, 520, 350, 500);
        AddEnemy(830, 350, 800, 950);
        AddEnemy(1350, 370, 1300, 1460);

        AddCoin(180, 410);
        AddCoin(390, 330);
        AddCoin(590, 250);
        AddCoin(850, 340);
        AddCoin(1100, 260);
        AddCoin(1370, 360);
        AddCoin(1600, 310);
    }

    ResetPlayer();

    for (i = 0; i < coinCount; i++)
        coins[i].collected = false;
}

// Player movement
void UpdatePlayer(void)
{
    float moveSpeed = 5.0f;

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        player.rect.x -= moveSpeed;

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        player.rect.x += moveSpeed;

    if ((IsKeyPressed(KEY_SPACE) ||
         IsKeyPressed(KEY_UP) ||
         IsKeyPressed(KEY_W)) && player.grounded)
    {
        player.speedY = -13.0f;
        player.grounded = false;
    }

    // Horizontal collision
    for (int i = 0; i < platformCount; i++)
    {
        if (CheckCollisionRecs(
            player.rect, platforms[i].rect))
        {
            if (player.rect.x < platforms[i].rect.x)
                player.rect.x =
                    platforms[i].rect.x - player.rect.width;
            else
                player.rect.x =
                    platforms[i].rect.x + platforms[i].rect.width;
        }
    }

    // Gravity
    player.speedY += 0.55f;

    if (player.speedY > 12)
        player.speedY = 12;

    player.rect.y += player.speedY;
    player.grounded = false;

    // Vertical collision
    for (int i = 0; i < platformCount; i++)
    {
        if (CheckCollisionRecs(
            player.rect, platforms[i].rect))
        {
            if (player.speedY > 0)
            {
                player.rect.y =
                    platforms[i].rect.y - player.rect.height;

                player.speedY = 0;
                player.grounded = true;
            }
            else if (player.speedY < 0)
            {
                player.rect.y =
                    platforms[i].rect.y + platforms[i].rect.height;

                player.speedY = 0;
            }
        }
    }

    // Screen/world limits
    if (player.rect.x < 0)
        player.rect.x = 0;

    if (player.rect.x > 1768)
        player.rect.x = 1768;

    // Fall detection
    if (player.rect.y > SCREEN_H + 100)
    {
        lives--;

        if (lives <= 0)
            gameOver = true;
        else
            ResetPlayer();
    }
}

// Enemy movement
void UpdateEnemies(void)
{
    for (int i = 0; i < enemyCount; i++)
    {
        if (!enemies[i].active)
            continue;

        enemies[i].rect.x +=
            enemies[i].speed * enemies[i].direction;

        if (enemies[i].rect.x >= enemies[i].maxX)
            enemies[i].direction = -1;

        if (enemies[i].rect.x <= enemies[i].minX)
            enemies[i].direction = 1;

        // Player-enemy collision
        if (CheckCollisionRecs(
            player.rect, enemies[i].rect))
        {
            lives--;

            if (lives <= 0)
                gameOver = true;
            else
                ResetPlayer();

            return;
        }
    }
}

// Coin collection
void CollectCoins(void)
{
    for (int i = 0; i < coinCount; i++)
    {
        Rectangle coinRect = {
            coins[i].pos.x - 10,
            coins[i].pos.y - 10,
            20, 20
        };

        if (!coins[i].collected &&
            CheckCollisionRecs(player.rect, coinRect))
        {
            coins[i].collected = true;
            score += 10;
        }
    }
}

// Check level completion
void CheckLevel(void)
{
    Rectangle door = { 1700, 470, 40, 80 };

    if (CheckCollisionRecs(player.rect, door))
    {
        if (level == 1)
        {
            level = 2;
            LoadLevel(level);
        }
        else
        {
            gameWon = true;
        }
    }
}

// Draw game world
void DrawWorld(void)
{
    // Background
    DrawRectangle(-1000, -1000, 4000, 2000,
                  (Color){ 135, 206, 235, 255 });

    // Clouds
    DrawCircle(200, 100, 30, RAYWHITE);
    DrawCircle(235, 100, 35, RAYWHITE);
    DrawCircle(270, 100, 25, RAYWHITE);

    DrawCircle(800, 150, 30, RAYWHITE);
    DrawCircle(835, 150, 35, RAYWHITE);

    // Platforms
    for (int i = 0; i < platformCount; i++)
    {
        DrawRectangleRec(platforms[i].rect, DARKBROWN);

        DrawRectangle(
            platforms[i].rect.x,
            platforms[i].rect.y,
            platforms[i].rect.width,
            8,
            GREEN
        );
    }

    // Coins
    for (int i = 0; i < coinCount; i++)
    {
        if (!coins[i].collected)
        {
            DrawCircleV(coins[i].pos, 11, GOLD);
            DrawCircleLines(
                coins[i].pos.x,
                coins[i].pos.y,
                11,
                ORANGE
            );
        }
    }

    // Enemies
    for (int i = 0; i < enemyCount; i++)
    {
        if (enemies[i].active)
        {
            DrawRectangleRec(enemies[i].rect, RED);

            DrawCircle(
                enemies[i].rect.x + 8,
                enemies[i].rect.y + 10,
                4, WHITE
            );

            DrawCircle(
                enemies[i].rect.x + 22,
                enemies[i].rect.y + 10,
                4, WHITE
            );
        }
    }

    // Player
    DrawRectangleRec(player.rect, BLUE);

    DrawCircle(
        player.rect.x + 22,
        player.rect.y + 12,
        5, WHITE
    );

    DrawRectangle(
        player.rect.x + 17,
        player.rect.y + 25,
        12, 5, DARKBLUE
    );

    // Exit door
    DrawRectangle(1700, 470, 40, 80, BROWN);
    DrawCircle(1730, 510, 3, GOLD);
}

// Draw HUD
void DrawHUD(void)
{
    DrawRectangle(0, 0, SCREEN_W, 45,
                  (Color){ 20, 25, 40, 230 });

    DrawText(TextFormat("SCORE: %d", score),
             20, 12, 20, GOLD);

    DrawText(TextFormat("LIVES: %d", lives),
             220, 12, 20, RED);

    DrawText(TextFormat("LEVEL: %d", level),
             400, 12, 20, WHITE);

    DrawText("A/D or ARROWS: MOVE | SPACE: JUMP",
             570, 14, 14, RAYWHITE);
}

// Main function
int main(void)
{
    InitWindow(SCREEN_W, SCREEN_H,
               "Mario Style Adventure - C Game");

    SetTargetFPS(60);

    camera.target = (Vector2){ player.rect.x, 300 };
    camera.offset = (Vector2){ SCREEN_W / 2, SCREEN_H / 2 };
    camera.rotation = 0;
    camera.zoom = 1.0f;

    LoadLevel(1);

    while (!WindowShouldClose() &&
           !gameOver && !gameWon)
    {
        UpdatePlayer();
        UpdateEnemies();
        CollectCoins();
        CheckLevel();

        // Camera follows player
        camera.target.x = player.rect.x + 16;

        if (camera.target.x < SCREEN_W / 2)
            camera.target.x = SCREEN_W / 2;

        if (camera.target.x > 1800 - SCREEN_W / 2)
            camera.target.x = 1800 - SCREEN_W / 2;

        BeginDrawing();

        ClearBackground(SKYBLUE);

        BeginMode2D(camera);
        DrawWorld();
        EndMode2D();

        DrawHUD();

        EndDrawing();
    }

    // End screen
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        if (gameWon)
        {
            DrawText("YOU WIN!",
                     360, 180, 55, GREEN);
        }
        else
        {
            DrawText("GAME OVER",
                     330, 180, 55, RED);
        }

        DrawText(TextFormat("FINAL SCORE: %d", score),
                 350, 280, 30, GOLD);

        DrawText("Close window to exit",
                 350, 360, 20, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
