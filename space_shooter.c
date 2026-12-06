
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_BULLETS 100
#define MAX_ENEMIES 30

typedef struct {
    int x, y;
    int active;
} Object;

Object bullets[MAX_BULLETS];
Object enemies[MAX_ENEMIES];

int playerX = WIDTH / 2;
int score = 0;
int lives = 3;
int frame = 0;
int gameOver = 0;

// Console cursor position
void gotoXY(int x, int y) {
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// Hide console cursor
void hideCursor() {
    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 100;
    cursor.bVisible = FALSE;

    SetConsoleCursorInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &cursor
    );
}

// Initialize game
void initialize() {
    int i;

    playerX = WIDTH / 2;
    score = 0;
    lives = 3;
    frame = 0;
    gameOver = 0;

    for (i = 0; i < MAX_BULLETS; i++)
        bullets[i].active = 0;

    for (i = 0; i < MAX_ENEMIES; i++)
        enemies[i].active = 0;
}

// Create bullet
void shootBullet() {
    int i;

    for (i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i].x = playerX;
            bullets[i].y = HEIGHT - 2;
            bullets[i].active = 1;
            break;
        }
    }
}

// Create enemy
void createEnemy() {
    int i;

    for (i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) {
            enemies[i].x = rand() % WIDTH;
            enemies[i].y = 0;
            enemies[i].active = 1;
            break;
        }
    }
}

// Player controls
void input() {
    if (_kbhit()) {
        int key = _getch();

        if (key == 'a' || key == 'A') {
            if (playerX > 0)
                playerX--;
        }

        else if (key == 'd' || key == 'D') {
            if (playerX < WIDTH - 1)
                playerX++;
        }

        else if (key == ' ') {
            shootBullet();
        }

        else if (key == 'q' || key == 'Q') {
            gameOver = 1;
        }
    }
}

// Update bullets and enemies
void update() {
    int i, j;

    frame++;

    // Move bullets upward
    for (i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].y--;

            if (bullets[i].y < 0)
                bullets[i].active = 0;
        }
    }

    // Spawn enemies
    int spawnRate = 15 - score / 100;

    if (spawnRate < 4)
        spawnRate = 4;

    if (frame % spawnRate == 0)
        createEnemy();

    // Move enemies
    int enemySpeed = 5 - score / 200;

    if (enemySpeed < 2)
        enemySpeed = 2;

    if (frame % enemySpeed == 0) {
        for (i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].active) {
                enemies[i].y++;

                // Enemy reaches player area
                if (enemies[i].y >= HEIGHT - 1) {
                    enemies[i].active = 0;
                    lives--;

                    if (lives <= 0)
                        gameOver = 1;
                }
            }
        }
    }

    // Bullet-enemy collision
    for (i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active)
            continue;

        for (j = 0; j < MAX_ENEMIES; j++) {
            if (!enemies[j].active)
                continue;

            if (bullets[i].x == enemies[j].x &&
                bullets[i].y == enemies[j].y) {

                bullets[i].active = 0;
                enemies[j].active = 0;

                score += 10;
                break;
            }
        }
    }
}

// Draw game screen
void render() {
    char screen[HEIGHT][WIDTH + 1];
    int i, j;

    // Empty screen
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            screen[i][j] = ' ';

        screen[i][WIDTH] = '\0';
    }

    // Draw bullets
    for (i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active &&
            bullets[i].x >= 0 &&
            bullets[i].x < WIDTH &&
            bullets[i].y >= 0 &&
            bullets[i].y < HEIGHT) {

            screen[bullets[i].y][bullets[i].x] = '|';
        }
    }

    // Draw enemies
    for (i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].active &&
            enemies[i].x >= 0 &&
            enemies[i].x < WIDTH &&
            enemies[i].y >= 0 &&
            enemies[i].y < HEIGHT) {

            screen[enemies[i].y][enemies[i].x] = 'V';
        }
    }

    // Draw player
    screen[HEIGHT - 1][playerX] = 'A';

    // Print screen
    gotoXY(0, 0);

    printf("========== SPACE SHOOTER ==========\n");
    printf("Score: %d     Lives: %d\n", score, lives);
    printf("Controls: A = Left | D = Right | SPACE = Shoot | Q = Quit\n");

    printf("+");
    for (i = 0; i < WIDTH; i++)
        printf("-");
    printf("+\n");

    for (i = 0; i < HEIGHT; i++) {
        printf("|%s|\n", screen[i]);
    }

    printf("+");
    for (i = 0; i < WIDTH; i++)
        printf("-");
    printf("+\n");

    fflush(stdout);
}

// Main game
int main() {
    char restart;

    srand((unsigned int)time(NULL));

    do {
        initialize();

        system("cls");
        hideCursor();

        while (!gameOver) {
            input();
            update();
            render();

            Sleep(60);
        }

        gotoXY(0, HEIGHT + 6);

        printf("\n========== GAME OVER ==========\n");
        printf("Final Score: %d\n", score);
        printf("Do you want to play again? (Y/N): ");

        restart = _getch();

    } while (restart == 'y' || restart == 'Y');

    system("cls");
    printf("Thanks for playing SPACE SHOOTER!\n");

    return 0;
}
