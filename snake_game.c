#include <SDL2/SDL.h>
#include<stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE   20
#define GRID_WIDTH  30
#define GRID_HEIGHT 20
#define WINDOW_WIDTH  (GRID_WIDTH * CELL_SIZE)
#define WINDOW_HEIGHT (GRID_HEIGHT * CELL_SIZE)

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point body[GRID_WIDTH * GRID_HEIGHT];
    int length;
    int dx, dy; // direction
} Snake;

typedef struct {
    Point position;
} Food;

void reset_snake(Snake *s) {
    s->length = 3;
    s->body[0] = (Point){ GRID_WIDTH/4, GRID_HEIGHT/4 };
    s->dx = 1; s->dy = 0; // moving right
    for (int i = 1; i < s->length; i++) {
        s->body[i].x = s->body[0].x - i;
        s->body[i].y = s->body[0].y;
    }
}

void place_food(Food *f, Snake *s) {
    int ok = 0;
    while (!ok) {
        ok = 1;
        f->position.x = rand() % GRID_WIDTH;
        f->position.y = rand() % GRID_HEIGHT;
        for (int i = 0; i < s->length; i++) {
            if (s->body[i].x == f->position.x && s->body[i].y == f->position.y)
                ok = 0;
        }
    }
}

void handle_input(Snake *s, int *quit) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT)
            *quit = 1;
        else if (e.type == SDL_KEYDOWN) {
            switch (e.key.keysym.sym) {
                case SDLK_ESCAPE: *quit = 1; break;
                case SDLK_UP:    if (s->dy == 0) { s->dx = 0; s->dy = -1; } break;
                case SDLK_DOWN:  if (s->dy == 0) { s->dx = 0; s->dy = 1; }  break;
                case SDLK_LEFT:  if (s->dx == 0) { s->dx = -1; s->dy = 0; } break;
                case SDLK_RIGHT: if (s->dx == 0) { s->dx = 1; s->dy = 0; }  break;
            }
        }
    }
}

int update_snake(Snake *s, Food *f) {
    // move body
    for (int i = s->length - 1; i > 0; i--)
        s->body[i] = s->body[i - 1];

    // move head
    s->body[0].x += s->dx;
    s->body[0].y += s->dy;

    // wall collision
    if (s->body[0].x < 0 || s->body[0].x >= GRID_WIDTH ||
        s->body[0].y < 0 || s->body[0].y >= GRID_HEIGHT)
        return 0;

    // self collision
    for (int i = 1; i < s->length; i++)
        if (s->body[i].x == s->body[0].x && s->body[i].y == s->body[0].y)
            return 0;

    // food eaten
    if (s->body[0].x == f->position.x && s->body[0].y == f->position.y) {
        s->length++;
        place_food(f, s);
    }

    return 1;
}

void render(SDL_Renderer *r, Snake *s, Food *f) {
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    // draw food
    SDL_SetRenderDrawColor(r, 255, 0, 0, 255);
    SDL_Rect foodRect = { f->position.x * CELL_SIZE, f->position.y * CELL_SIZE, CELL_SIZE, CELL_SIZE };
    SDL_RenderFillRect(r, &foodRect);

    // draw snake
    SDL_SetRenderDrawColor(r, 0, 255, 0, 255);
    for (int i = 0; i < s->length; i++) {
        SDL_Rect rect = { s->body[i].x * CELL_SIZE, s->body[i].y * CELL_SIZE, CELL_SIZE, CELL_SIZE };
        SDL_RenderFillRect(r, &rect);
    }

    SDL_RenderPresent(r);
}

int main(int argc, char *args[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Snake Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    srand(time(NULL));

    Snake snake;
    Food food;
    reset_snake(&snake);
    place_food(&food, &snake);

    int quit = 0;
    Uint32 lastMove = 0;

    while (!quit) {
        handle_input(&snake, &quit);

        Uint32 now = SDL_GetTicks();
        if (now - lastMove > 100) { // move every 100ms
            if (!update_snake(&snake, &food)) {
                reset_snake(&snake);
                place_food(&food, &snake);
            }
            lastMove = now;
        }

        render(renderer, &snake, &food);
        SDL_Delay(10);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
