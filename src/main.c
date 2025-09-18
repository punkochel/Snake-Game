#include "raylib.h"
#include <stdlib.h> /* for malloc, free */
#include <time.h> /* for time(NULL) in random seed */

typedef struct Vector2i {
	int x;
	int y;
} Vector2i;

enum {
	screenWidth = 800,	/* Window size by default width */
	screenHeight = 450,	/* Window size by default height */
    scoreToWin = 100    /* The number of points required to win */
};

typedef struct Screen {
    float lastScale;    /* Last screen scaling. For adaptive GUI. */
} Screen;

Screen screen = {1.0f};

/* Game impl */

typedef struct Game {
    int isStart;    /* Is the game running? */
    int isLost;     /* Shows whether a tail collision has occurred */
    int isPause;    /* Is the game paused? */
    int isWin;      /* Did the player win? */
} Game;

Game game = {1, 0, 0, 0};

void DrawGameOver()
{
    const char* msg = "Game Over";
    int fontSize = (int)84 * screen.lastScale;
    int textWidth = MeasureText(msg, fontSize);
    DrawText(
        msg,
        GetScreenWidth() / 2 - textWidth / 2,
        GetScreenHeight() / 2 - fontSize / 2,
        fontSize, MAROON);
}

void DrawPause()
{
    const char* msg = "Pause";
    int fontSize = (int)72 * screen.lastScale;
    int textWidth = MeasureText(msg, fontSize);
    DrawText(
        msg,
        GetScreenWidth() / 2 - textWidth / 2,
        GetScreenHeight() / 4 - fontSize / 2,
        fontSize, ORANGE);
}

void DrawWin()
{
    const char* msg = "Victory";
    int fontSize = (int)84 * screen.lastScale;
    int textWidth = MeasureText(msg, fontSize);
    DrawText(
        msg,
        GetScreenWidth() / 2 - textWidth / 2,
        GetScreenHeight() / 2 - fontSize / 2,
        fontSize, DARKPURPLE);
}

/* Field impl */

typedef struct Field {
	int maxCellsX;			/* Number of cells in the playing field in width */
	int maxCellsY;			/* Number of cells in the playing field in height */
	Vector2i* matrix;		/* Matrix of the field */
	int cellSize;			/* Size of the playing field cell */
	int marginVertical; 	/* Vertical margin from window edge */
	int marginHorizontal;	/* Horizontal margin from window edge */
	int padding; 			/* Padding inside the field */
} Field;

Field field = {25, 20, NULL, 0, 5, 5, 1};

void DrawField()
{

	for (int i = 0; i < field.maxCellsX; ++i)
	{
		for (int j = 0; j < field.maxCellsY; ++j)
		{
			DrawRectangle(field.matrix[i].x, field.matrix[j].y, field.cellSize, field.cellSize, RAYWHITE);
		}
	}
}

void CalculateCellSizeOfField()
{
	int w = GetScreenWidth();
    int h = GetScreenHeight();

    screen.lastScale = (float)(w + h) / (screenWidth + screenHeight);

	w -= field.padding * field.maxCellsX + field.marginHorizontal * 2;
	w = (int)w * 0.7f; 	/* 70% of the screen */
	w /= field.maxCellsX;

	h -= field.padding * field.maxCellsY + field.marginVertical * 2;
	h = (int)h * 1.0f; /* 100% of the screen */
	h /= field.maxCellsY;

	field.cellSize = (h < w) ? h : w;
}

void CalculateMatrixOfField()
{
    if (!field.matrix)
    {
        field.matrix = malloc(sizeof(int) * field.maxCellsX * field.maxCellsY);
    }

    for (int i = 0; i < field.maxCellsX; ++i)
    {
        for (int j = 0; j < field.maxCellsY; ++j)
        {
            field.matrix[i].x = field.marginHorizontal + i * (field.padding + field.cellSize);
            field.matrix[j].y = field.marginVertical + j * (field.padding + field.cellSize);
        }
    }
}

/* Snake impl */

typedef enum Direction {
	Up,
	Down,
	Right,
	Left
} Direction;

typedef struct Tail {
	int x;				/* Width index of the field matrix */
	int y;				/* Height index of the field matrix */
	struct Tail* next;	/* The next part of tail info */
} Tail;

typedef struct Snake {
	int x;					/* Width index of the field matrix */
	int y;					/* Height index of the field matrix */
	Direction currentDir; 	/* Current direction of the snake's head */
    Direction nextDir;      /* Next direction of the snake's head in the next frame */
	int score;				/* Amount of food eaten */
    Color color;            /* Color of the snake's head */
	Tail* next;				/* The begining of the snake's tail */
    Tail* last;             /* The tip of the snake's tail */
} Snake;

Snake snake = {0, 0, Right, Right, 0, {0, 158, 47, 255}, NULL, NULL};

void DrawSnake()
{
	Vector2 size = {field.cellSize, field.cellSize};

    for (Tail* p = snake.next; p; p = p->next)
    {
        DrawRectangleV(
            (Vector2){field.matrix[p->x].x, field.matrix[p->y].y}, size, GREEN);
    }

    Vector2 pos = {field.matrix[snake.x].x, field.matrix[snake.y].y};
    
    DrawRectangleV(pos, size, snake.color);
}

/* Used when the snake ate the food */
void AddTail()
{
    Tail* t = malloc(sizeof(Tail));
    t->next = NULL;
    if (!snake.next)
    {
        t->x = snake.x;
        t->y = snake.y;
        snake.next = t;
        snake.last = t;
    }
    else
    {
        t->x = snake.last->x;
        t->y = snake.last->y;
        snake.last->next = t;
        snake.last = t;
    }
}

void FreeTail()
{
    for (Tail* p = snake.next; p; )
    {
        Tail* t = p;
        p = p->next;
        free(t);
    }
}

/* Food impl */

typedef struct Food {
    int x;
    int y;
} Food;

Food food;

void CalculateFoodPosition()
{
    for(int flag, x, y; ; )
    {
        flag = 0;
        x = GetRandomValue(0, field.maxCellsX-1);
        y = GetRandomValue(0, field.maxCellsY-1);

        if (snake.x == x && snake.y == y)
            continue;

        for (Tail* p = snake.next; p; p = p->next)
        {
            if (p->x == x && p->y == y)
            {
                flag = 1;
                break;
            }
        }

        if (flag)
        {
            continue;
        }
        else
        {
            food.x = x;
            food.y = y;
            break;
        }
    }
}

void DrawFood()
{
    DrawRectangle(
        field.matrix[food.x].x, field.matrix[food.y].y,
        field.cellSize, field.cellSize, RED);
}

/* GUI impl */

typedef struct UIElement {
    int fontSize;
    int posX;
    int posY;
} UIElement;

UIElement scoreUI;

void CalculateGUIPosition()
{
    scoreUI.fontSize = 24 * screen.lastScale;
    scoreUI.posX = field.matrix[field.maxCellsX-1].x + field.cellSize + 20 * screen.lastScale;
    scoreUI.posY = 10 * screen.lastScale;
}

void DrawGUI()
{
    DrawText(
        TextFormat("Score: %03i", snake.score),
        scoreUI.posX, scoreUI.posY, scoreUI.fontSize, BLUE); 
}

int main(void)
{
    SetRandomSeed(time(NULL));

    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetWindowState(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    /* SetWindowMinSize(screenWidth, screenHeight); */
    SetTargetFPS(240);

    Image icon = LoadImage("resources/logo.png");
    SetWindowIcon(icon);
    UnloadImage(icon);

    InitAudioDevice();
    Music foodMusic = LoadMusicStream("resources/food.mp3");
    foodMusic.looping = false;
    SetMusicVolume(foodMusic, 1.f);

    Music bgMusic = LoadMusicStream("resources/bg_music.mp3");
    bgMusic.looping = true;
    SetMusicVolume(bgMusic, 0.1f);
    PlayMusicStream(bgMusic);

    CalculateCellSizeOfField();
    CalculateMatrixOfField();
    CalculateGUIPosition();
    CalculateFoodPosition();

    const double delay = 0.2f;
    double nextUpdate = 0.0f;

    while (!WindowShouldClose())
    {
        if (!game.isPause && !game.isLost) /* if the game is not paused and the game is not over */
            UpdateMusicStream(bgMusic);

        if (IsMusicStreamPlaying(foodMusic))
            UpdateMusicStream(foodMusic);

    	if (IsWindowResized())
    	{
			CalculateCellSizeOfField();
            CalculateMatrixOfField();
            CalculateGUIPosition();
    	}

    	switch (GetKeyPressed())
        {
            case KEY_UP:
                if (snake.currentDir != Down)
                    snake.nextDir = Up;
                break;
            case KEY_DOWN:
                if (snake.currentDir != Up)
                    snake.nextDir = Down;
                break;
            case KEY_RIGHT:
                if (snake.currentDir != Left)
                    snake.nextDir = Right;
                break;
            case KEY_LEFT:
                if (snake.currentDir != Right)
                    snake.nextDir = Left;
                break;
            case KEY_P:
            case KEY_PAUSE:
                game.isPause = !game.isPause;
                break;

        }

    	if (GetTime() >= nextUpdate && !game.isPause)
    	{
            if (game.isLost)
            {
                static int blink = 0;
                if (!blink)
                {
                    snake.color = LIME;
                    blink++;
                }
                else
                {
                    snake.color = GOLD;
                    blink--;
                }
            }

            if (game.isStart)
            {
                if (snake.currentDir != snake.nextDir) /* Fix rotate the snake on 180 */
                {
                    snake.currentDir = snake.nextDir;
                }

                int prevX = snake.x;
                int prevY = snake.y;
                for (Tail* p = snake.next; p; p = p->next)
                {
                    int tx = p->x; /* Temp x, y */
                    int ty = p->y;
                    p->x = prevX;
                    p->y = prevY;
                    prevX = tx;
                    prevY = ty;
                }

                switch (snake.currentDir)
                {
                    case Up:
                        snake.y -= 1;
                        if (snake.y < 0)
                            snake.y = field.maxCellsY - 1;
                        break;
                    case Down:
                        snake.y += 1;
                        if (snake.y == field.maxCellsY)
                            snake.y = 0;
                        break;
                    case Right:
                        snake.x += 1;
                        if (snake.x == field.maxCellsX)
                            snake.x = 0;
                        break;
                    case Left:
                        snake.x -= 1;
                        if (snake.x < 0)
                            snake.x = field.maxCellsX - 1;
                        break;
                }

                if (snake.x == food.x && snake.y == food.y)
                {
                    PlayMusicStream(foodMusic);
                    AddTail();
                    CalculateFoodPosition();
                    snake.score++;
                    if (snake.score >= scoreToWin)
                    {
                        game.isStart = 0;
                        game.isWin = 1;
                    }
                }

                /* Collision with tail less than 4 is impossible */
                if (snake.score >= 4)
                {
                    for (Tail* p = snake.next; p; p = p->next)
                    {
                        if (snake.x == p->x && snake.y == p->y)
                        {
                            game.isStart = 0;
                            game.isLost = 1;
                            break;
                        }
                    }
                }
            }
            nextUpdate = GetTime() + delay;
    	}

        BeginDrawing();
        ClearBackground(LIGHTGRAY);
        DrawField();
        DrawGUI();
        DrawFood();
        DrawSnake();
        if (game.isLost)
        {
            DrawGameOver();
        }
        if (game.isPause)
        {
            DrawPause();
        }
        if (game.isWin)
        {
            DrawWin();
        }
        EndDrawing();
    }

    UnloadMusicStream(foodMusic);
    UnloadMusicStream(bgMusic);
    CloseAudioDevice();
    CloseWindow();

    FreeTail();
    free(field.matrix);

    return 0;
}
