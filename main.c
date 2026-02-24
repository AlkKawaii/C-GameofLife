#include <raylib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#define CELL_SIZE 40
#define GRID_SIZE 15

#define WIDTH CELL_SIZE * GRID_SIZE
#define HEIGHT CELL_SIZE * GRID_SIZE

int mod (int a, int b)
{
  return (a % b + b) % b;
}

int countNeighbors (int grid[GRID_SIZE][GRID_SIZE], int x, int y)
{
  int dirs[8][2] = {{ 0, 1},
                    { 0,-1},
                    {-1, 0},
                    { 1, 0},
                    { 1, 1},
                    { 1,-1},
                    {-1, 1},
                    {-1,-1}};

  int count = 0;
  for (int i = 0; i < 8; i++) {
    int rx = mod(x + dirs[i][0], GRID_SIZE);
    int ry = mod(y + dirs[i][1], GRID_SIZE);

    if(grid[ry][rx]){
      count++;
    }
  }
  return count;
}

typedef enum {
  ERASING,
  INSERTING,
} State;

int main ()
{

  InitWindow(WIDTH, HEIGHT, "Conway's Game of Life");
  SetTargetFPS(60);

  int grid[GRID_SIZE][GRID_SIZE] = {0};
  int nextGrid[GRID_SIZE][GRID_SIZE] = {0};

  bool pause = false;

  grid[0][1] = 1;
  grid[1][2] = 1;
  grid[2][0] = 1;
  grid[2][1] = 1;
  grid[2][2] = 1;

  while (!WindowShouldClose()) {
    if (IsKeyPressed(KEY_SPACE)){
      pause = !pause;
    }
    if (IsKeyPressed(KEY_R)){
      memset(grid, 0, sizeof(grid));
    }
    if (!pause){
      for (int x = 0; x < GRID_SIZE; x++) {
        for (int y = 0; y < GRID_SIZE; y++) {
          int count = countNeighbors(grid, x, y);
          if (grid[y][x]){
            if (count <2 || count > 3){
              nextGrid[y][x] = 0;
            } else {
              nextGrid[y][x] = 1;
            }
          } else if (count == 3)
            nextGrid[y][x] = 1;
        }
      }
      memcpy(grid, nextGrid, sizeof(grid));
      memset(nextGrid, 0, sizeof(nextGrid));
      usleep(100000);
    }
    BeginDrawing();
    {
      for (int x = 0; x < GRID_SIZE; x++) {
        for (int y = 0; y < GRID_SIZE; y++) {
          if (grid[y][x]) {
            DrawRectangle(x*CELL_SIZE, y*CELL_SIZE, CELL_SIZE, CELL_SIZE, WHITE);
          } else {
            DrawRectangle(x*CELL_SIZE, y*CELL_SIZE, CELL_SIZE, CELL_SIZE, BLACK);
          }
        }
      }

      if (pause) {
        Vector2 pos = GetMousePosition();
        int x = (int) pos.x / CELL_SIZE;
        int y = (int) pos.y / CELL_SIZE;

        DrawRectangle(x*CELL_SIZE, y*CELL_SIZE, CELL_SIZE, CELL_SIZE, (Color){ 200, 200, 200, 200});
        static State state = ERASING;
        static Vector2 lastPos = {-1};
        if (IsKeyPressed(KEY_TAB)){
          state = !state;
          lastPos = (Vector2) {-1};
        }

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && !(lastPos.x == x &&  lastPos.y == y)){
          grid[y][x] = state;
          lastPos = (Vector2){ x, y };
        }
        DrawText("Edit Mode", WIDTH-100, 2, 16, RED);
        DrawText(state ? "INSERTING" : "ERASING", WIDTH-100, 20, 16, RED);

      }
      DrawFPS(2, 2);
    }
    EndDrawing();
  }
  CloseWindow();
  return 0;
}
