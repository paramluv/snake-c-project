#ifndef TYPES_H
#define TYPES_H

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
} Segment;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    Segment *segments;
    int length;
    int capacity;
    Direction direction;
} Snake;

typedef struct {
    Position position;
    int active;
} Food;

typedef enum {
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER,
    WON
} GameStatus;

typedef struct {
    Snake snake;
    Food food;

    Direction pendingDirection;

    int score;
    int highScore;

    float moveInterval;
    float moveTimer;

    GameStatus status;

    int difficulty;
} GameState;

#endif
