#include <iostream>
#include <list>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <SDL.h>

using namespace std;

const int WIDTH = 20;
const int HEIGHT = 15;
const int BLOCK_SIZE = 40;
const int INITIAL_DELAY = 130;
const int MIN_DELAY = 50;

enum class Direction { LEFT, RIGHT, DOWN, UP };

// --- ÉTAT GLOBAL ---
SDL_Window *window = nullptr; 
SDL_Renderer *renderer = nullptr;
list<SDL_Point> snake;
SDL_Point fruit;
Direction direction = Direction::RIGHT;
int score = 0;
int currentDelay = INITIAL_DELAY;

bool operator==(const SDL_Point &lhs, const SDL_Point &rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

// Fonction pour mettre à jour le titre en direct
void updateWindowTitle() {
    if (window) {
        string title = "SNAKE | Score: " + to_string(score);
        SDL_SetWindowTitle(window, title.c_str());
    }
}

void rdfruit() {
    bool collision;
    do {
        collision = false;
        fruit.x = rand() % WIDTH;
        fruit.y = rand() % HEIGHT;
        for (const auto& pt : snake) {
            if (pt == fruit) { collision = true; break; }
        }
    } while (collision);
}

void initGame() {
    score = 0;
    currentDelay = INITIAL_DELAY;
    direction = Direction::RIGHT;
    snake.clear();
    snake.push_back({1, 5});
    snake.push_back({2, 5});
    snake.push_back({3, 5});
    rdfruit();
    updateWindowTitle(); // Reset du titre au début
}

bool handleEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) return true;
        if (e.type == SDL_KEYDOWN) {
            switch (e.key.keysym.scancode) {
                case SDL_SCANCODE_ESCAPE: return true;
                case SDL_SCANCODE_RIGHT: if (direction != Direction::LEFT) direction = Direction::RIGHT; break;
                case SDL_SCANCODE_LEFT:  if (direction != Direction::RIGHT) direction = Direction::LEFT; break;
                case SDL_SCANCODE_DOWN:  if (direction != Direction::UP) direction = Direction::DOWN; break;
                case SDL_SCANCODE_UP:    if (direction != Direction::DOWN) direction = Direction::UP; break;
                default: break;
            }
        }
    }
    return false;
}

bool updateState() {
    SDL_Point head = snake.back();
    SDL_Point newPoint = head;

    if (direction == Direction::RIGHT) newPoint.x++;
    else if (direction == Direction::LEFT) newPoint.x--;
    else if (direction == Direction::UP) newPoint.y--;
    else if (direction == Direction::DOWN) newPoint.y++;

    if (newPoint.x >= WIDTH) newPoint.x = 0;
    else if (newPoint.x < 0) newPoint.x = WIDTH - 1;
    if (newPoint.y >= HEIGHT) newPoint.y = 0;
    else if (newPoint.y < 0) newPoint.y = HEIGHT - 1;

    for (const auto& part : snake) {
        if (newPoint == part) return true;
    }

    snake.push_back(newPoint);

    if (newPoint == fruit) {
        score++;
        currentDelay = max(MIN_DELAY, INITIAL_DELAY - (score * 3));
        updateWindowTitle(); // Mise à jour du titre quand on mange !
        rdfruit();
    } else {
        snake.pop_front();
    }

    return false;
}

void renderState() {
    SDL_SetRenderDrawColor(renderer, 15, 15, 15, 255);
    SDL_RenderClear(renderer);

    // Grille
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    for(int i=0; i <= WIDTH; ++i) SDL_RenderDrawLine(renderer, i*BLOCK_SIZE, 0, i*BLOCK_SIZE, HEIGHT*BLOCK_SIZE);
    for(int j=0; j <= HEIGHT; ++j) SDL_RenderDrawLine(renderer, 0, j*BLOCK_SIZE, WIDTH*BLOCK_SIZE, j*BLOCK_SIZE);

    // Serpent
    for (const auto& pt : snake) {
        if (pt == snake.back()) SDL_SetRenderDrawColor(renderer, 50, 255, 50, 255);
        else SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
        SDL_Rect rect { pt.x * BLOCK_SIZE + 1, pt.y * BLOCK_SIZE + 1, BLOCK_SIZE - 2, BLOCK_SIZE - 2 };
        SDL_RenderFillRect(renderer, &rect);
    }

    // Fruit
    SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
    SDL_Rect fRect { fruit.x * BLOCK_SIZE + 4, fruit.y * BLOCK_SIZE + 4, BLOCK_SIZE - 8, BLOCK_SIZE - 8 };
    SDL_RenderFillRect(renderer, &fRect);

    SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]) {
    srand(static_cast<unsigned>(time(NULL)));
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return -1;

    window = SDL_CreateWindow("SNAKE C++ PRO", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              WIDTH * BLOCK_SIZE, HEIGHT * BLOCK_SIZE, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    initGame();

    bool quit = false;
    while (!quit) {
        quit = handleEvents();
        if (updateState()) {
            SDL_Delay(1000);
            initGame();
        }
        renderState();
        SDL_Delay(currentDelay);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}