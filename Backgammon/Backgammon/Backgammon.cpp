#define _CRT_SECURE_NO_WARNINGS

#include <conio.h>
#include <stdio.h>
#include <locale.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "Gotoxy.h"
#include "TextColour.h"

#define DIE_CHEAT 0
#define ESC_KEY 27
#define BLACK_SYMBOL "()"
#define WHITE_SYMBOL "()"
#define ODD_POINT_SYMBOL_UP ".."
#define ODD_POINT_SYMBOL_DOWN ".."
#define EVEN_POINT_SYMBOL_UP "\\/"
#define EVEN_POINT_SYMBOL_DOWN "/\\"
#define DIE_DOT_SYMBOL 254
#define DIE_SPACE_SYMBOL 32
#define DEFAULT_COLOUR 15
#define WHITE_COLOUR 224
#define BLACK_COLOUR 95
#define CHECKED_BLUE_C 159
#define CAN_GREEN 160
#define CANT_RED 79
#define DIR_COURT_DOWN 3
#define DIR_COURT_UP 4
#define NOC NumberOfChequers
#define CC ChequerColour
#define PU PossibleUses
#define N Number
#define C Colour


enum FileType
{
    SAVE_STEP_BY_STEP,
    SAVE_BOARD_STATUS,
    HALL_OF_FAME
};

enum Colour
{
    NONE,
    BLACK,
    WHITE,
    BLUE,
    GREEN,
    RED
};

enum PrintPointOptions
{
    NONE_OPTIONS,
    CHECKED_BLUE,
    CAN_MOVE_GREEN,
    CANT_MOVE_RED
};

void PrintChequer(Colour c, PrintPointOptions o)
{
    switch (o)
    {
    case NONE_OPTIONS:
        if (c == WHITE)
        {
            TextColour(WHITE_COLOUR);
            printf(WHITE_SYMBOL);
        }
        else if (c == BLACK)
        {
            TextColour(BLACK_COLOUR);
            printf(BLACK_SYMBOL);
        }
        break;
    case CHECKED_BLUE:
        if (c == WHITE)
        {
            TextColour(CHECKED_BLUE_C);
            printf(WHITE_SYMBOL);
        }
        else if (c == BLACK)
        {
            TextColour(CHECKED_BLUE_C);
            printf(BLACK_SYMBOL);
        }
        break;
    case CAN_MOVE_GREEN:
        if (c == WHITE)
        {
            TextColour(CAN_GREEN);
            printf(WHITE_SYMBOL);
        }
        else if (c == BLACK)
        {
            TextColour(CAN_GREEN);
            printf(BLACK_SYMBOL);
        }
        break;
    case CANT_MOVE_RED:
        if (c == WHITE)
        {
            TextColour(CANT_RED);
            printf(WHITE_SYMBOL);
        }
        else if (c == BLACK)
        {
            TextColour(CANT_RED);
            printf(BLACK_SYMBOL);
        }
        break;
    }
    TextColour(DEFAULT_COLOUR);
}

struct Die
{
    int Number;
    int PossibleUses = 1;
};
void Die_SetRandValue(Die* die)
{
    if (DIE_CHEAT)
    {
        printf("Die cheat: ");
        scanf_s("%d", &die->Number);
    }
    else
    {
        die->Number = rand() % 6 + 1;
    }
}
void Die_PrintDie(Die* die, int x, int y)
{
    TextColour(DEFAULT_COLOUR);
    gotoxy(x + 3, y - 1);
    printf("%dx", die->PossibleUses);
    TextColour(240);
    //TextColour(112);
    gotoxy(x, y);
    printf("%c%c%c%c%c%c%c%c%c", 218, 196, 196, 196, 196, 196, 196, 196, 191);

    int n = die->Number;
    int a = n > 1 ? DIE_DOT_SYMBOL : DIE_SPACE_SYMBOL;
    int b = n > 3 ? DIE_DOT_SYMBOL : DIE_SPACE_SYMBOL;
    gotoxy(x, y + 1);
    printf("%c %c   %c %c",179, a, b, 179);
    gotoxy(x, y + 2);
    int c = n == 6 ? DIE_DOT_SYMBOL : DIE_SPACE_SYMBOL;
    int d = n % 2 == 1 ? DIE_DOT_SYMBOL : DIE_SPACE_SYMBOL;
    printf("%c %c %c %c %c",179, c, d, c, 179);
    gotoxy(x, y + 3);
    printf("%c %c   %c %c",179, b, a, 179);
    
    gotoxy(x, y + 4);
    printf("%c%c%c%c%c%c%c%c%c", 192, 196, 196, 196, 196, 196, 196, 196, 217);
    TextColour(DEFAULT_COLOUR);
}

struct Point
{
    int Number;
    Colour ChequerColour = NONE;
    int NumberOfChequers = 0;
};
Colour Point_PopChequer(Point* point)
{
    point->NumberOfChequers--;
    Colour c = point->ChequerColour;
    if (point->NumberOfChequers == 0)
    {
        point->ChequerColour = NONE;
    }
    return c;
}
void Point_PushChequer(Point* point, Colour colour)
{
    point->NumberOfChequers++;
    if (point->NumberOfChequers == 1)
    {
        point->ChequerColour = colour;
    }
}
int* Point_PointPosition(Point* point)
{
    int n = point->Number;
    int xy[2] = {0, 0};
    if (n >= 1 && n <= 6)
    {
        xy[0] = 5 * (12 - n) + 12;
        xy[1] = 20;
    }
    else if (n >= 7 && n <= 12)
    {
        xy[0] = 5 * (12 - n) + 5;
        xy[1] = 20;
    }
    else if (n >= 13 && n <= 18)
    {
        xy[0] = 5 * (n - 12);
        xy[1] = 6;
    }
    else if (n >= 19 && n <= 24)
    {
        xy[0] = 5 * (n - 12) + 7;
        xy[1] = 6;
    }
    return xy;
}
void Point_Print_Number(Point* p, int x, int y, int a)
{
    gotoxy(x, y + (a * 6));
    printf("  ");
    gotoxy(x, y + (a * 6));
    TextColour(DEFAULT_COLOUR);
    if (p->NumberOfChequers >= 7)
    {
        printf("%d", p->NumberOfChequers);
    }
}
void Point_Print_Default(Point* p)
{
    TextColour(DEFAULT_COLOUR);
    if (p->Number % 2 == 0)
    {
        if (p->Number >= 13)
        {
            printf(EVEN_POINT_SYMBOL_UP);
        }
        else
        {
            printf(EVEN_POINT_SYMBOL_DOWN);
        }
    }
    else
    {
        if (p->Number >= 13)
        {
            printf(ODD_POINT_SYMBOL_UP);
        }
        else
        {
            printf(ODD_POINT_SYMBOL_DOWN);
        }
    }
}
void Point_Print_Options(Point* p, int i, PrintPointOptions o = NONE_OPTIONS, Colour nowTurn = NONE)
{
    if (o == CHECKED_BLUE && (i == p->NumberOfChequers - 1 || (i == 5 && p->NumberOfChequers > 5)))
    {
        PrintChequer(p->ChequerColour, o);
    }
    else if ((o == CAN_MOVE_GREEN || o == CANT_MOVE_RED) && (i == 5 && p->NumberOfChequers > 5))
    {
        PrintChequer(nowTurn, o);
    }
    else
    {
        PrintChequer(p->ChequerColour, NONE_OPTIONS);
    }
}
void Point_Print(Point* p, PrintPointOptions o = NONE_OPTIONS, Colour nowTurn = NONE)//, int cursorPosition)
{
    int x = Point_PointPosition(p)[0];
    int y = Point_PointPosition(p)[1];
    int a = p->Number >= 13 ? 1 : -1;

    for (int i = 0; i < 6; i++)
    {
        gotoxy(x, y + (a * i));
        if (p->NumberOfChequers > i)
        {
            Point_Print_Options(p, i, o, nowTurn);
        }
        else
        {
            if ((o == CAN_MOVE_GREEN || o == CANT_MOVE_RED) && (i == p->NumberOfChequers || (i == 5 && p->NumberOfChequers > 5)))
            {
                PrintChequer(nowTurn, o);
            }
            else
            {
                Point_Print_Default(p);
            }
        }
    }
    Point_Print_Number(p, x, y, a);
}

struct Bar
{
    Colour Colour;
    int NumberOfChequers = 0;
};
void Bar_PushChequer(Bar* bar)
{
    bar->NumberOfChequers++;
}
Colour Bar_PopChequer(Bar* bar)
{
    bar->NumberOfChequers--;
    return bar->Colour;
}
void Bar_Print(Bar* bar, int x, int y)
{
    for (int i = 1; i < 16; i++)
    {
        gotoxy(x, y + i);
        printf("%c%c%c%c",186, 176, 176, 186);
    }
    for (int i = 0; i < bar[0].NumberOfChequers; i++)
    {
        gotoxy(x + 1, y + 7 - i);
        TextColour(BLACK_COLOUR);
        printf(BLACK_SYMBOL);
    }
    for (int i = 0; i < bar[1].NumberOfChequers; i++)
    {
        gotoxy(x + 1, y + 9 + i);
        TextColour(WHITE_COLOUR);
        printf(WHITE_SYMBOL);
    }
    TextColour(DEFAULT_COLOUR);
}

struct Court
{
    Colour Colour;
    int NumberOfChequers = 0;
};
void Court_PushChequer(Court* court)
{
    court->NumberOfChequers++;
}
int* Court_Position(Court* court)
{
    int xy[2];
    xy[0] = 75;
    xy[1] = court->Colour == BLACK ? 6 : 20;
    return xy;
}
void Court_Print(Court* c, PrintPointOptions o = NONE_OPTIONS)
{
    int* xy = Court_Position(c);
    int x = xy[0];
    int y = xy[1];
    int cD = c->Colour == BLACK ? DIR_COURT_DOWN : DIR_COURT_UP;
    gotoxy(x, y);
    int count = 0;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            gotoxy(2 * i + x, cD == DIR_COURT_DOWN ? y + j : y - j);

            if (c->NumberOfChequers > count)
            {
                if (c->Colour == BLACK)
                {
                    TextColour(BLACK_COLOUR);
                    printf(BLACK_SYMBOL);
                }
                else// if (c->Colour == WHITE)
                {
                    TextColour(WHITE_COLOUR);
                    printf(WHITE_SYMBOL);
                }
            }
            else if (c->NumberOfChequers == count && (o == CANT_MOVE_RED || o == CAN_MOVE_GREEN))
            {
                PrintChequer(c->Colour, o);
            }
            else
            {
                TextColour(DEFAULT_COLOUR);
                printf("%c%c", 178, 178);
            }
            count++;
        }
    }
}

struct Game
{
    Point Points[24] = {};
    Bar Bar[2] = {};
    Court Courts[2] = {};
    Die Dice[2] = {};
    int BlackScore = 0;
    int WhiteScore = 0;
    Colour NowTurn = NONE;
};
Game Game_InitFromFile(const char* fN)
{
    Game g;
    FILE* f;
    f = fopen(fN, "r");
    if (f != NULL)
    {
        char l[8];
        fscanf(f, "%s", l);
        //if (line == "STATUS_")
        //{
            int i = 1;
            while (fscanf(f, "%s", l) > 0)
            {
                if (i <= 24)
                {
                    Point* p = &g.Points[i - 1];
                    p->CC = (l[3] == 'B' ? BLACK : (l[3] == 'W' ? WHITE : NONE));
                    p->N = i;
                    p->NOC = (l[5] - '0') * 10 + (l[6] - '0');
                }
                else
                {
                    int n = (l[3] - '0') * 10 + (l[4] - '0');
                    switch (i)
                    {
                    case 25:
                        g.Bar[0].C = BLACK;
                        g.Bar[0].NOC = n;
                        break;
                    case 26:
                        g.Bar[1].C = WHITE;
                        g.Bar[1].NOC = n;
                        break;
                    case 27:
                        g.Courts[0].C = BLACK;
                        g.Courts[0].NOC = n;
                        break;
                    case 28:
                        g.Courts[1].C = WHITE;
                        g.Courts[1].NOC = n;
                        break;
                    case 29:
                        g.Dice[0].N = l[3] - '0';
                        g.Dice[0].PU = l[5] - '0';
                        break;
                    case 30:
                        g.Dice[1].N = l[3] - '0';
                        g.Dice[1].PU = l[5] - '0';
                        break;
                    case 31:
                        g.NowTurn = (l[3] == 'B' ? BLACK : WHITE);
                    }
                }
                i++;
            }
            fclose(f);
        //}
        //else
        //{
            
        //}
    }
    return g;
}
Game Game_Init()
{
    Game g;

    g.Courts[0].Colour = BLACK;
    g.Courts[0].NumberOfChequers = 0;
    g.Courts[1].Colour = WHITE;
    g.Courts[1].NumberOfChequers = 0;

    for (int i = 0; i < 24; i++)
    {
        g.Points[i].Number = i + 1;
        if (i == 0 || i == 11 || i == 16 || i == 18)
        {
            g.Points[i].ChequerColour = BLACK;
        }
        else if (i == 5 || i == 7 || i == 12 || i == 23)
        {
            g.Points[i].ChequerColour = WHITE;
        }

        if (i == 0 || i == 23)
        {
            g.Points[i].NumberOfChequers = 2;
        }
        else if (i == 5 || i == 11 || i == 12 || i == 18)
        {
            g.Points[i].NumberOfChequers = 5;
        }
        else if (i == 7 || i == 16)
        {
            g.Points[i].NumberOfChequers = 3;
        }
    }

    g.Bar[0].Colour = BLACK;
    g.Bar[1].Colour = WHITE;

    return g;
}
void Game_SaveMoveToFile(Game* game, int fromPointNumber, int toPointNumber, const char* fN)
{
    FILE* file = fopen(fN, "a");
    fprintf(file, "D0:%d:%dx;", game->Dice[0].Number, game->Dice[0].PossibleUses);
    fprintf(file, "D1:%d:%dx;", game->Dice[1].Number, game->Dice[1].PossibleUses);
    fprintf(file, "NT:%c;", game->NowTurn == BLACK ? 'B' : 'W');
    if (fromPointNumber < 10)
    {
        fprintf(file, "0");
    }
    fprintf(file, "%d->", fromPointNumber);
    if (toPointNumber < 10)
    {
        fprintf(file, "0");
    }
    fprintf(file, "%d", toPointNumber);

    if (game->Points[toPointNumber - 1].NumberOfChequers == 1 && game->Points[toPointNumber - 1].ChequerColour != game->NowTurn)
    {
        fprintf(file, "*\n");
    }
    else
    {
        fprintf(file, "-\n");
    }

    fclose(file);
}
void Game_PrintMessage(const char message[])
{
    gotoxy(83, 14);
    TextColour(DEFAULT_COLOUR);
    printf("%s", message);
}
int Game_AllChequersInHouse(Game* game, Colour colour)
{
    int chequerCount = game->Courts[colour == BLACK ? 0 : 1].NumberOfChequers;
    const int n = colour == BLACK ? 24 : 6;
    for (int i = (colour == BLACK ? 19 : 1); i <= n; i++)
    {
        if (game->Points[i - 1].ChequerColour == colour)
        {
            chequerCount += game->Points[i - 1].NumberOfChequers;
        }
    }
    if (chequerCount == 15)
    {
        return 1;
    }
    return 0;
}
int Game_LastChequerInHouse(Game* game, int pointNumber)
{
    if (game->NowTurn == BLACK)
    {
        for (int i = 19; i < pointNumber; i++)
        {
            if (game->Points[i - 1].NumberOfChequers > 0 && game->Points[i - 1].ChequerColour == game->NowTurn)
            {
                return 0;
            }
        }
    }
    else
    {
        for (int i = 6; i > pointNumber; i--)
        {
            if (game->Points[i - 1].NumberOfChequers > 0 && game->Points[i - 1].ChequerColour == game->NowTurn)
            {
                return 0;
            }
        }
    }
    return 1;
}
int Game_CanMove1(Game* g, int f, int t, Die d0, Die d1, int d0PU, int d1PU, int d0N, int d1N);
int Game_CanMove(Game* g, int f, int t, int test = 0)
{
    if ((g->Points[f - 1].NumberOfChequers > 0 && g->Points[f - 1].ChequerColour == g->NowTurn) || test == 1)
    {
        int a = g->NowTurn == BLACK ? 1 : -1;
        Die d0 = g->Dice[0];
        Die d1 = g->Dice[1];
        int d0PU = d0.PossibleUses;
        int d1PU = d1.PossibleUses;
        int d0N = d0.Number;
        int d1N = d1.Number;
        int c1 = f + (a * d0N) == t && d0PU > 0;
        int c2 = f + (a * d1N) == t && d1PU > 0;
        if (c1 || c2 || Game_CanMove1(g, f, t, d0, d1, d0PU, d1PU, d0N, d1N))
        {
            if (g->Points[t - 1].NumberOfChequers == 0 || g->Points[t - 1].ChequerColour == g->NowTurn
                || (g->Points[t - 1].ChequerColour != g->NowTurn && g->Points[t - 1].NumberOfChequers == 1))
            {
                return 1;
            }
        }
    }
    return 0;
}
int Game_CanMove1(Game* g, int f, int t, Die d0, Die d1, int d0PU, int d1PU, int d0N, int d1N)
{
    int a = g->NowTurn == BLACK ? 1 : -1;
    int c3 = f + (a * d0N) + (a * d1N) == t && d0PU > 0 && d1PU > 0
        && (Game_CanMove(g, f, f + (a * d0N), 1)
            || Game_CanMove(g, f, f + (a * d1N), 1));
    int c4 = d0N == d1N && f + (a * 2 * d0N) == t && d0PU + d1PU > 1
        && Game_CanMove(g, f, f + (a * d0N), 1);
    int c5 = d0N == d1N && f + (a * 3 * d0N) == t && d0PU + d1PU > 2
        && Game_CanMove(g, f, f + (a * d0N), 1)
        && Game_CanMove(g, f + (a * d0N), f + (a * 2 * d0N), 1);
    int c6 = d0N == d1N && f + (a * 4 * d0N) == t && d0PU + d1PU > 3
        && Game_CanMove(g, f, f + (a * d0N), 1)
        && Game_CanMove(g, f + (a * d0N), f + (a * 2 * d0N), 1)
        && Game_CanMove(g, f + (a * 2 * d0N), f + (a * 3 * d0N), 1);
    if (c3 || c4 || c5 || c6)
    {
        return 1;
    }
    return 0;
}
int Game_CanMoveToCourt1(Game* g, int f)
{
    Die d0 = g->Dice[0];
    Die d1 = g->Dice[1];
    int a = g->NowTurn == BLACK ? 1 : -1;
    int to = g->NowTurn == BLACK ? 25 : 0;
    int d0PU = d0.PossibleUses;
    int d1PU = d1.PossibleUses;
    int d0N = d0.Number;
    int d1N = d1.Number;
    int x = d0N == d1N && f + (a * 2 * d0N) == to && d0PU + d1PU > 1
        && Game_CanMove(g, f, f + (a * d0N), 1);
    int y = d0N == d1N && f + (a * 3 * d0N) == to && d0PU + d1PU > 2
        && Game_CanMove(g, f, f + (a * d0N), 1)
        && Game_CanMove(g, f + (a * d0N), f + (a * 2 * d0N), 1);
    int z = d0N == d1N && f + (a * 4 * d0N) == to && d0PU + d1PU > 3
        && Game_CanMove(g, f, f + (a * d0N), 1)
        && Game_CanMove(g, f + (a * d0N), f + (a * 2 * d0N), 1)
        && Game_CanMove(g, f + (a * 2 * d0N), f + (a * 3 * d0N), 1);
    if (x || y || z)
        return 1;
    return 0;
}
int Game_CanMoveToCourt2(Game* g, int f)
{
    Die d0 = g->Dice[0];
    Die d1 = g->Dice[1];
    int a = g->NowTurn == BLACK ? 1 : -1;
    int to = g->NowTurn == BLACK ? 25 : 0;
    int d0PU = d0.PossibleUses;
    int d1PU = d1.PossibleUses;
    int d0N = d0.Number;
    int d1N = d1.Number;
    int x = a == 1 && f + d0N > to && d0PU > 0 && Game_LastChequerInHouse(g, f);
    int y = a == 1 && f + d1N > to && d1PU > 0 && Game_LastChequerInHouse(g, f);
    int z = a == -1 && f + d0N < to && d0PU > 0 && Game_LastChequerInHouse(g, f);
    int cA = a == -1 && f + d1N < to && d1PU > 0 && Game_LastChequerInHouse(g, f);
    if (x || y || z || cA)
        return 1;
    return 0;
}
int Game_CanMoveToCourt(Game* g, int f)
{
    if (Game_AllChequersInHouse(g, g->NowTurn))
    {
        Die d0 = g->Dice[0];
        Die d1 = g->Dice[1];
        int a = g->NowTurn == BLACK ? 1 : -1;
        int to = g->NowTurn == BLACK ? 25 : 0;
        int d0PU = d0.PossibleUses;
        int d1PU = d1.PossibleUses;
        int d0N = d0.Number;
        int d1N = d1.Number;

        int x = f + (a * d0N) == to && d0PU > 0;
        int y = f + (a * d1N) == to && d1PU > 0;
        int z = f + (a * d0N) + (a * d1N) == to && d0PU > 0 && d1PU > 0
            && (Game_CanMove(g, f, f + (a * d0N), 1)
                || Game_CanMove(g, f, f + (a * d1N), 1));

        if (x || y || z || Game_CanMoveToCourt1(g, f) || Game_CanMoveToCourt2(g, f))
            return 1;
    }
    return 0;
}
int Game_CanMoveFromBar(Game* game, int toPointNumber)
{
    int a = game->NowTurn == BLACK ? 0 : -25;
    Point p = game->Points[toPointNumber - 1];

    if ((toPointNumber == abs(a + game->Dice[0].Number) && game->Dice[0].PossibleUses > 0)
        || (toPointNumber == abs(a + game->Dice[1].Number) && game->Dice[1].PossibleUses > 0))
    {
        if (p.NumberOfChequers <= 1 || (p.NumberOfChequers > 1 && p.ChequerColour == game->NowTurn))
        {
            return 1;
        }
    }
    return 0;
}
void Game_MoveChequer(Game* g, int f, int t)
{
    Game_SaveMoveToFile(g, f, t, "Replay02.txt");

    Die* d0 = &g->Dice[0];
    Die* d1 = &g->Dice[1];
    Point* p = &g->Points[t - 1];

    if ((f + d0->Number == t && d0->PossibleUses > 0) || (f - d0->Number == t && d0->PossibleUses > 0))
    {
        d0->PossibleUses--;
    }
    else if ((f + d1->Number == t && d1->PossibleUses > 0) || (f - d1->Number == t && d1->PossibleUses > 0))
    {
        d1->PossibleUses--;
    }

    if (p->NumberOfChequers == 1 && p->ChequerColour != g->NowTurn)
    {
        Bar_PushChequer(&g->Bar[g->NowTurn == BLACK ? 1 : 0]); // input chequer of oposite colour
        p->NumberOfChequers--;
        p->ChequerColour = g->NowTurn;
    }

    Point_PushChequer(p, Point_PopChequer(&g->Points[f - 1]));

}
void Game_MoveChequerFromBar(Game* g, int t)
{
    if (Game_CanMoveFromBar(g, t))
    {
        Game_SaveMoveToFile(g, 99, t, "Replay02.txt");
        const int a = g->NowTurn == BLACK ? 0 : 1;
        if (t == abs((a * 25) - g->Dice[0].Number))
        {
            g->Dice[0].PossibleUses--;
        }
        else if (t == abs((a * 25) - g->Dice[1].Number))
        {
            g->Dice[1].PossibleUses--;
        }

        if (g->Points[t - 1].NumberOfChequers == 1 && g->Points[t - 1].ChequerColour != g->NowTurn)
        {
            Point_PopChequer(&g->Points[t - 1]);
            Bar_PushChequer(&g->Bar[1 - a]);
            g->Points[t - 1].ChequerColour = g->NowTurn;
        }
        Point_PushChequer(&g->Points[t - 1], Bar_PopChequer(&g->Bar[a]));
    }
    else// if no moves are posible
    {
        Game_PrintMessage("No possible moves!");
    }
}
void Game_MoveChequerToCourt(Game* game, int f)
{
    Game_SaveMoveToFile(game, f, 0, "Replay02.txt");
    Die* d0 = &game->Dice[0];
    Die* d1 = &game->Dice[1];
    if ((f + d0->Number >= 25 && d0->PossibleUses > 0) || (f - d0->Number <= 0 && d0->PossibleUses > 0))
    {
        d0->PossibleUses--;
    }
    else if ((f + d1->Number >= 25 && d1->PossibleUses > 0) || (f - d1->Number <= 0 && d1->PossibleUses > 0))
    {
        d1->PossibleUses--;
    }

    if (Point_PopChequer(&game->Points[f - 1]) == BLACK)
    {
        Court_PushChequer(&game->Courts[0]);
    }
    else
    {
        Court_PushChequer(&game->Courts[1]);
    }
}
void Game_PrintBorder(int x, int y)
{
    gotoxy(x, y);
    printf("%c", 201);
    for (int j = 0; j < 2; j++)
    {
        int a = j == 0 ? 203 : 202;
        for (int i = 0; i < 33; i++)
        {
            printf("%c", 205);
        }
        printf("%c%c%c%c", a, 205, 205, a);
        for (int i = 0; i < 33; i++)
        {
            printf("%c", 205);
        }
        gotoxy(x + 1, y + 16);
    }
    gotoxy(x + 71, y);
    printf("%c", 187);
    gotoxy(x, y + 16);
    printf("%c", 200);
    gotoxy(x + 71, y + 16);
    printf("%c", 188);
    for (int i = 0; i < 15; i++)
    {
        gotoxy(x, y + i + 1);
        printf("%c", 186);
        gotoxy(x + 71, y + i + 1);
        printf("%c", 186);
    }

}
void Game_ResetInput()
{
    gotoxy(93, 10);
    printf("  ");
    gotoxy(83, 12);
    printf("                    ");
    gotoxy(83, 13);
    printf("                    ");
    gotoxy(83, 14);
    printf("                    ");
}
void Game_PrintBoardGame1(Game* game)
{
    for (int i = 13; i <= 18; i++)
    {
        gotoxy(5 * (i - 12), 4);
        printf("%d   ", game->Points[i - 1].Number);
        gotoxy(5 * (i - 12), 5);
        Point_Print(&game->Points[i - 1]);
    }
    for (int i = 19; i <= 24; i++)
    {
        gotoxy(5 * (i - 12) + 7, 4);
        printf("%d   ", game->Points[i - 1].Number);
        gotoxy(5 * (i - 12) + 7, 5);
        Point_Print(&game->Points[i - 1]);
    }

    for (int i = 12; i >= 7; i--)
    {
        gotoxy(5 * (12 - i) + 5, 22);
        printf("%d   ", game->Points[i - 1].Number);
        gotoxy(5 * (12 - i) + 5, 21);
        Point_Print(&game->Points[i - 1]);
    }
    for (int i = 6; i >= 1; i--)
    {
        gotoxy(5 * (12 - i) + 12, 22);
        printf("%d   ", game->Points[i - 1].Number);
        gotoxy(5 * (12 - i) + 12, 21);
        Point_Print(&game->Points[i - 1]);
    }
}
void Game_PrintBoardGame2(Game* game)
{
    Court_Print(&game->Courts[0]);
    Court_Print(&game->Courts[1]);

    for (int i = 0; i < 2; i++)
    {
        Die_PrintDie(&game->Dice[i], 10 * i + 83, 4);
    }

    gotoxy(83, 10);
    if (game->NowTurn == BLACK)
    {
        TextColour(BLACK_COLOUR);
        printf("Black turn");
    }
    else
    {
        TextColour(WHITE_COLOUR);
        printf("White turn");
    }
}
void Game_PrintBoardGame(Game* game)
{
    Game_ResetInput();
    Game_PrintBorder(1, 5);
    gotoxy(1, 1);
    printf("Podstawy programowania - project no 1");
    gotoxy(50, 1);
    TextColour(WHITE_COLOUR);
    printf("Player 1");
    gotoxy(65, 1);
    TextColour(BLACK_COLOUR);
    printf("Player 2");
    TextColour(DEFAULT_COLOUR);
    Bar_Print(game->Bar, 35, 5);

    Game_PrintBoardGame1(game);
    Game_PrintBoardGame2(game);

    TextColour(DEFAULT_COLOUR);
}
void Game_EndOfTurn(Game* game)
{
    Die_SetRandValue(&game->Dice[0]);
    Die_SetRandValue(&game->Dice[1]);

    if (game->Dice[0].Number != game->Dice[1].Number)
    {
        game->Dice[0].PossibleUses = 1;
        game->Dice[1].PossibleUses = 1;
    }
    else
    {
        game->Dice[0].PossibleUses = 2;
        game->Dice[1].PossibleUses = 2;
    }
    game->NowTurn = (game->NowTurn == BLACK ? WHITE : BLACK);
}
int Game_AnyMovePossible(Game* g)
{
    int a = g->NowTurn == BLACK ? 1 : -1;
    int b = g->NowTurn == BLACK ? 18 : 0;
    if ((g->NowTurn == BLACK && g->Bar[0].NumberOfChequers == 0) || (g->NowTurn == WHITE && g->Bar[1].NumberOfChequers == 0))
    {
        for (int i = 0; i < 24; i++)
        {
            for (int d = 0; d < 2; d++)
            {
                if (Game_CanMove(g, g->Points[i].Number, g->Points[i].Number + (a * g->Dice[d].Number)))
                    return 1;
            }
            /*
            if (Game_CanMove(game, game->Points[i].Number, game->Points[i].Number + (a * game->Dice[0].Number)))
            {
                return 1;
            }
            if (Game_CanMove(game, game->Points[i].Number, game->Points[i].Number + (a * game->Dice[1].Number)))
            {
                return 1;
            }
            */
        }

        if (Game_AllChequersInHouse(g, g->NowTurn))
        {
            for (int i = b; i < b + 5; i++)
            {
                if (Game_CanMoveToCourt(g, g->Points[i].Number))
                    return 1;
            }
        }
    }
    else
    {
        for (int i = abs(b - 18); i < abs(b - 18) + 5; i++)
        {
            if (Game_CanMoveFromBar(g, g->Points[i].Number))
                return 1;
        }
    }

    return 0;
}
void Game_X(FILE* f, int a)
{
    if (a < 10)
        fprintf(f, "0");
    fprintf(f, "%d\n", a);
}
void Game_SaveStatusToFile(Game* g, const char fN[])
{
    FILE* f = fopen(fN, "w");
    fprintf(f, "STATUS\n");
    int x, i;
    for (i = 1; i < 25; i++)
    {
        /*
        char colour = 'N';
        if (game->Points[i - 1].ChequerColour == BLACK)
        {
            colour = 'B';
        }
        else if (game->Points[i - 1].ChequerColour == WHITE)
        {
            colour = 'W';
        }
        */
        Point p = g->Points[i - 1];
        Colour l = p.ChequerColour;
        char c = (l == BLACK ? 'B' : (l == WHITE ? 'W' : 'N'));
        
        //Game_X(f, i);
        if (i < 10)
            fprintf(f, "0");
        fprintf(f, "%d:%c-", i, c);

        x = p.NumberOfChequers;
        Game_X(f, x);
        //if (x < 10)
        //    fprintf(f, "0");
        //fprintf(f, "%d\n", x);
    }
    for (i = 0; i < 2; i++)
    {
        x = g->Bar[i].NumberOfChequers;
        fprintf(f, "B%d:", i);

        Game_X(f, x);
        //if (x < 10)
        //    fprintf(f, "0");
        //fprintf(f, "%d\n", x);
    }
    for (i = 0; i < 2; i++)
    {
        x = g->Courts[i].NumberOfChequers;
        fprintf(f, "A%d:", i);

        Game_X(f, x);
        //if (x < 10)
        //    fprintf(f, "0");
        //fprintf(f, "%d\n", x);
    }
    for (i = 0; i < 2; i++)
    {
        Die d = g->Dice[i];
        fprintf(f, "D%d:%d:%dx\n", i, d.Number, d.PossibleUses);
    }

    fprintf(f, "NT:%c\n", g->NowTurn == BLACK ? 'B' : 'W');
    /*
    if (game->NowTurn == BLACK)
    {
        fprintf(f, "NT:%c\n", 'B');
    }
    else
    {
        fprintf(f, "NT:%c\n", 'W');
    }
    */
    fclose(f);
}
void PrintBackgammonHeader()
{
    /*
     ___                ___          ___                              __
    |   \     /\       /    |  /    /         /\     |\  /| |\  /|   /  \   |\    |
    |___/    /  \     /     | /    /         /  \    | \/ | | \/ |  /    \  | \   |
    |   \   /____\   |      |/\   |   ___   /____\   |    | |    | |      |	|  \  |
    |   |  /      \   \     |  \   \    /  /      \  |    | |    |  \    /  |   \ |
    |___/ /        \   \___ |   \   \__/  /        \ |    | |    |   \__/   |    \|
    */
    gotoxy(0, 0);
    printf(" ___                ___          ___                              __\n");
    printf("|   \\     /\\       /    |  /    /         /\\     |\\  /| |\\  /|   /  \\   |\\    |\n");
    printf("|___/    /  \\     /     | /    /         /  \\    | \\/ | | \\/ |  /    \\  | \\   |\n");
    printf("|   \\   /____\\   |      |/\\   |   ___   /____\\   |    | |    | |      |	|  \\  |\n");
    printf("|   |  /      \\   \\     |  \\   \\    /  /      \\  |    | |    |  \\    /  |   \\ |\n");
    printf("|___/ /        \\   \\___ |   \\   \\__/  /        \\ |    | |    |   \\__/   |    \\|\n");
}
void PrintPage_SaveStatusToFile(Game* game)
{
    system("cls");
    PrintBackgammonHeader();
    gotoxy(0, 10);
    printf("Your savefiles:\n");
    system("dir \S*.txt /b");
    printf("\n");
    printf("How do You want to name the savefile?\n > ");
    char filename[100];
    char temp[110];
    scanf("%s", filename);
    strcpy(temp, "Save_");
    strcat(temp, filename);
    strcat(temp, ".txt");
    Game_SaveStatusToFile(game, temp);
}
int Game_CapturePossible1(Game* g, int b)
{
    Die* d0 = &g->Dice[0], * d1 = &g->Dice[1];
    Colour n = g->NowTurn;
    int a = (n == BLACK ? 1 : -1), d0PU = d0->PossibleUses, d1PU = d1->PossibleUses, d0N = d0->Number, d1N = d1->Number;
    if (d0N == d1N)
    {
        for (int j = 0; j < 3; j++)
        {
            Point px = g->Points[b + ((j + 2) * d1N) - 1];
            if (Game_CanMove(g, b, b + ((j + 2) * d0N))
                && d0PU + d1PU > j + 1
                && px.NumberOfChequers == 1
                && px.ChequerColour != n)
            {
                return b;
            }
        }
    }
    return 0;
}
int Game_CapturePossible(Game* g)
{
    Die* d0 = &g->Dice[0],* d1 = &g->Dice[1];
    Colour n = g->NowTurn;
    int a = (n == BLACK ? 1 : -1), d0PU = d0->PossibleUses, d1PU = d1->PossibleUses, d0N = d0->Number, d1N = d1->Number;

    for (int i = 1; i <= 24; i++)
    {
        int b = (n == BLACK ? i : 25 - i);
        Point p0 = g->Points[b + (a * d0N) - 1], p1 = g->Points[b + (a * d1N) - 1], p01 = g->Points[b + (a * (d0N + d1N)) - 1];
        if ((Game_CanMove(g, b, b + (a * d0N)) && d0PU > 0 && p0.NOC == 1 && p0.CC != n)
            || (Game_CanMove(g, b, b + (a * d1N)) && d1PU > 0 && p1.NOC == 1 && p1.CC != n)
            || (Game_CanMove(g, b, b + (a * (d0N + d1N))) && d0PU > 0 && d1PU > 0 && p01.NOC == 1 && p01.CC != n))
            return b;
        /*
        if (Game_CanMove(g, b, b + (a * d1N)) && d1PU > 0 && p1.NumberOfChequers == 1 && p1.ChequerColour != n)
        {
            return b;
        }
        if (Game_CanMove(g, b, b + (a * (d0N + d1N))) && d0PU > 0 && d1PU > 0 && p01.NumberOfChequers == 1 && p01.ChequerColour != n)
        {
            return b;
        }
        */
        if (int x = Game_CapturePossible1(g, b) != 0)
            return x;
    }
    return 0;
}
int Game_CapturePossibleFromBar(Game* game)
{
    int a = game->NowTurn == BLACK ? 0 : 25;
    for (int i = 0; i < 2; i++)
    {
        if (Game_CanMoveFromBar(game, abs(a - game->Dice[i].Number))
            && game->Points[abs(a - game->Dice[i].Number) - 1].ChequerColour != game->NowTurn
            && game->Points[abs(a - game->Dice[i].Number) - 1].NumberOfChequers == 1)
        {
            return game->Points[abs(a - game->Dice[i].Number) - 1].Number;
        }
    }
    return 0;
}
int Game_MoveToCourtPossible(Game* game)
{
    int a = game->NowTurn == BLACK ? 19 : 1;
    for (int i = a; i <= a + 5; i++)
    {
        if (Game_CanMoveToCourt(game, a))
        {
            return 1;
        }
    }
    return 0;
}

int Game_PrintFromBarToPoint()
{
    gotoxy(83, 12);
    printf("From: Bar");
    gotoxy(83, 13);
    printf("To: ");
    int t = 1;
    scanf_s("%d", &t);
    return t;
}
int Game_RealGame_YesChequerOnBar(Game* g)
{
    // return:
    // 1 if no possible moves
    // 0 if there is possible move
    const int a = g->NowTurn == BLACK ? 0 : 25;
    int pM = 0;
    for (int i = 0; i < 2; i++)
    {
        Point p = g->Points[abs(a - g->Dice[i].Number) - 1];
        if (Game_CanMoveFromBar(g, p.Number)
            && (Game_CapturePossibleFromBar(g) == p.Number || Game_CapturePossibleFromBar(g) == 0))
        {
            Point_Print(&p, CAN_MOVE_GREEN, g->NowTurn);
            pM++;
        }
        else
        {
            Point_Print(&p, CANT_MOVE_RED, g->NowTurn);
        }
    }
    if (pM == 0)
    {
        Game_EndOfTurn(g);
        return 1;
    }
    int t = Game_PrintFromBarToPoint();

    if (Game_CanMoveFromBar(g, t))
    {
        Game_MoveChequerFromBar(g, t);
        if (g->Dice[0].PossibleUses == 0 && g->Dice[1].PossibleUses == 0)
        {
            Game_EndOfTurn(g);
        }
    }

    Game_PrintBoardGame(g);
    return 0;
}

void Game_RealGame_NoChequerOnBar_PCPM_Court(Game* g, int f)
{
    Colour n = g->NowTurn;
    const int a = n == BLACK ? 1 : -1;
    Point_Print(&g->Points[f - 1], CHECKED_BLUE);
    if (Game_CanMoveToCourt(g, f) && Game_MoveToCourtPossible(g))
    {
        Court_Print(&g->Courts[a == 1 ? 0 : 1], CAN_MOVE_GREEN);
    }
    else if (Game_AllChequersInHouse(g, n))
    {
        Court_Print(&g->Courts[a == 1 ? 0 : 1], CANT_MOVE_RED);
    }
}
void Game_RealGame_NoChequerOnBar_PrintColouredPossibleMoves(Game* g, int f, int cP)
{
    Die* d0 = &g->Dice[0],* d1 = &g->Dice[1];
    int dN = d0->Number, d1N = d1->Number;
    Colour n = g->NowTurn;
    const int a = n == BLACK ? 1 : -1;
    Game_RealGame_NoChequerOnBar_PCPM_Court(g, f);

    for (int u0 = 0; u0 <= (dN == d1N ? 2 : 1); u0++)
    {
        for (int u1 = 0; u1 <= (dN == d1N ? 2 : 1); u1++)
        {
            if (u0 != 0 || u1 != 0)
            {
                Point p = g->Points[f + (a * ((u0 * dN) + (u1 * d1N))) - 1];

                if (a == 1 ? (f + (u0 * dN) + (u1 * d1N) <= 24) : (f - (u0 * dN) - (u1 * d1N) >= 1))
                {
                    if (Game_CanMove(g, f, f + (a * u0 * dN) + (a * u1 * d1N)) && (((cP > 0 && cP == f && p.CC != n && p.NOC == 1) || cP == 0) && Game_MoveToCourtPossible(g) == 0))
                        Point_Print(&p, CAN_MOVE_GREEN, WHITE);
                    else
                        Point_Print(&p, CANT_MOVE_RED, WHITE);
                }
            }
        }
    }
}
void Game_RG_NCOB_ToPN0_1(Game* g, int f)
{
    const int a = g->NowTurn == BLACK ? 1 : -1;
    Die* d0 = &g->Dice[0], * d1 = &g->Dice[1];
    int d0N = d0->Number, d1N = d1->Number;
    if (Game_CanMove(g, f, f + (a * d0N)))
    {
        Game_MoveChequer(g, f, f + (a * d0N));
        Game_MoveChequerToCourt(g, f + (a * d0N));
    }
    else
    {
        Game_MoveChequer(g, f, f + (a * d1N));
        Game_MoveChequerToCourt(g, f + (a * d1N));
    }
}
void Game_RealGame_NoChequerOnBar_ToPointNumberEq0(Game* g, int f)
{
    Die* d0 = &g->Dice[0], * d1 = &g->Dice[1];
    int a = g->NowTurn == BLACK ? 1 : -1, d0N = d0->N, d1N = d1->N;
    if (Game_CanMoveToCourt(g, f))
    {
        if (a == 1 ?
            (f + d0N >= 25 || f + d1N >= 25) :
            (f - d0N <= 0 || f + d1N <= 0))
            Game_MoveChequerToCourt(g, f);
        else if (a == 1 ?
            (f + d0N + d1N >= 25) :
            (f - d0N - d1N <= 0))
            Game_RG_NCOB_ToPN0_1(g, f);
        /*
        else if (a == 1 ?
            (f + (3 * d0N) >= 25) :
            (f - (3 * d0N) <= 0))
        {
            for (int i = 0; i < 2; i++)
            {
                Game_MoveChequer(g, f + (a * i * d0N), f + (a * (i + 1) * d0N));
            }
            Game_MoveChequerToCourt(g, f + (a * 2 * d0N));
        }
        */
        else// if (fromPointNumber + (a * 4 * game->Dies[0].Number) >= 25)
        {
            int y = (a == 1 ? (f + (3 * d0N) >= 25) : (f - (3 * d0N) <= 0)) ? 2 : 3;
            for (int i = 0; i < y; i++)
            {
                Game_MoveChequer(g, f + (a * i * d0N), f + (a * (i + 1) * d0N));
            }
            Game_MoveChequerToCourt(g, f + (a * y * d0N));
        }

        if (d0->PU == 0 && d1->PU == 0)
            Game_EndOfTurn(g);
        Game_PrintBoardGame(g);
    }
    else
    {
        Game_PrintBoardGame(g);
        Game_PrintMessage("Incorrect move!");
    }
}
void Game_RealGame_NoChequerOnBar_ToPointNumberNotEq0_1(Game* g, int f, int t)
{
    const int a = g->NowTurn == BLACK ? 1 : -1;
    Die* d0 = &g->Dice[0];
    Die* d1 = &g->Dice[1];
    int d0N = d0->Number, d1N = d1->Number;
    if (Game_CanMove(g, f, f + (a * d0N)))
    {
        Game_MoveChequer(g, f, f + (a * d0N));
        Game_MoveChequer(g, f + (a * d0N), t);
    }
    else
    {
        Game_MoveChequer(g, f, f + (a * d1N));
        Game_MoveChequer(g, f + (a * d1N), t);
    }
}
void Game_RealGame_NoChequerOnBar_ToPointNumberNotEq0(Game* g, int f, int t)
{
    const int a = g->NowTurn == BLACK ? 1 : -1;
    Die* d0 = &g->Dice[0];
    Die* d1 = &g->Dice[1];
    int d0N = d0->Number, d1N = d1->Number;
    if (t == f + (a * (d0N + d1N)))
    {
        Game_RealGame_NoChequerOnBar_ToPointNumberNotEq0_1(g, f, t);
    }
    else if (t == f + (a * 3 * d0N) || t == f + (a * 4 * d0N))
    {
        for (int i = 0; i < (t == f + (a * 3 * d0N) ? 3 : 4); i++)
        {
            Game_MoveChequer(g, f + (a * i * d0N), f + (a * (i + 1) * d0N));
        }
        /*
        Game_MoveChequer(g, f, f + (a * d0N));
        Game_MoveChequer(g, f + (a * d0N), f + (a * 2 * d0N));
        Game_MoveChequer(g, f + (a * 2 * d0N), t);
        */
    }
    /*
    else if (t == f + (a * 4 * d0N))
    {
        for (int i = 0; i < 4; i++)
        {
            Game_MoveChequer(g, f + (a * i * d0N), f + (a * (i + 1) * d0N));
        }
        /*
        Game_MoveChequer(g, f, f + (a * d0N));
        Game_MoveChequer(g, f + (a * d0N), f + (a * 2 * d0N));
        Game_MoveChequer(g, f + (a * 2 * d0N), f + (a * 3 * d0N));
        Game_MoveChequer(g, f + (a * 3 * d0N), t);
        
    }
*/
    else
    {
        Game_MoveChequer(g, f, t);
    }

    if (d0->PossibleUses == 0 && d1->PossibleUses == 0)
    {
        Game_EndOfTurn(g);
    }
    Game_PrintBoardGame(g);
}
int Game_RealGame_NoChequerOnBar_GetchF(Game* game)
{
    gotoxy(83, 12);
    printf("From: ");
    int f = 0;
    char a;
    do
    {
        a = _getch();
        if (a >= 0 + '0' && a <= 9 + '0')
        {
            f = f * 10 + (a - '0');
            printf("%c", a);
        }
        else if (a == ESC_KEY)
        {
            PrintPage_SaveStatusToFile(game);
            //Game_SaveStatusToFile(game, "Save02.txt");
            return -1;
        }
    } while (a != '\r');
    return f;
}
int Game_RealGame_NoChequerOnBar_GetchT()
{
    gotoxy(83, 13);
    printf("To: ");
    int t;
    scanf_s("%d", &t);
    return t;
}
void Game_RealGame_NoChequerOnBar1(Game* g, int f, int t, int cP)
{
    Colour n = g->NowTurn;
    Point p = g->Points[t - 1];
    if (Game_CanMove(g, f, t) && ((cP > 0 && cP == f && p.ChequerColour != n && p.NumberOfChequers == 1) || cP == 0) && Game_MoveToCourtPossible(g) == 0)
        Game_RealGame_NoChequerOnBar_ToPointNumberNotEq0(g, f, t);
    else
    {
        Game_PrintBoardGame(g);
        Game_PrintMessage("Incorrect move!");
    }
}
void Game_RealGame_NoChequerOnBar(Game* g)
{
    int cP = Game_CapturePossible(g), f = Game_RealGame_NoChequerOnBar_GetchF(g);
    Colour n = g->NowTurn;
    //scanf_s("%d", &fromPointNumber);
    if (f == -1)
        return;

    Point p = g->Points[f - 1];

    if (f >= 1 && f <= 24 && p.NumberOfChequers > 0 && p.ChequerColour == n)
    {
        Game_RealGame_NoChequerOnBar_PrintColouredPossibleMoves(g, f, cP);

        int t = Game_RealGame_NoChequerOnBar_GetchT();

        if (t == 0)
            Game_RealGame_NoChequerOnBar_ToPointNumberEq0(g, f);
        else
        {
            Game_RealGame_NoChequerOnBar1(g, f, t, cP);
        }

    }
    else
    {
        Game_PrintBoardGame(g);
        Game_PrintMessage("Incorrect choice!");
    }
}
void Game_RealGame(Game* game)
{
    while (game->Courts[0].NumberOfChequers != 15 || game->Courts[1].NumberOfChequers != 15)
    {
        if (Game_AnyMovePossible(game) == 0)
        {
            Game_PrintMessage("No possible moves!");
            while (_getch() != '\r')
            {

            }
            Game_EndOfTurn(game);
            Game_PrintBoardGame(game);
            continue;
        }
        else
        {
            if ((game->NowTurn == BLACK && game->Bar[0].NumberOfChequers == 0) || (game->NowTurn == WHITE && game->Bar[1].NumberOfChequers == 0))
            {
                Game_RealGame_NoChequerOnBar(game);
            }
            else// if ((game->NowTurn == BLACK && game->Bar[0].NumberOfChequers > 0) || (game->NowTurn == WHITE && game->Bar[1].NumberOfChequers > 0))
            {
                if (Game_RealGame_YesChequerOnBar(game))
                {
                    continue;
                }
            }

        }

        //Game_PrintBoardGame(game);
    }
}
void Game_StartGame(Game* game)
{
    do
    {
        Die_SetRandValue(&game->Dice[0]); // black die
        Die_SetRandValue(&game->Dice[1]); // white die
    } while (game->Dice[0].Number == game->Dice[1].Number);
    Game_PrintBoardGame(game);
    gotoxy(83, 10);
    if (game->Dice[0].Number > game->Dice[1].Number)
    {
        game->NowTurn = BLACK;
        TextColour(BLACK_COLOUR);
        printf("Black starts");
    }
    else if (game->Dice[0].Number < game->Dice[1].Number)
    {
        game->NowTurn = WHITE;
        TextColour(WHITE_COLOUR);
        printf("White starts");
    }
    TextColour(DEFAULT_COLOUR);
    Game_RealGame(game);
}

void PrintPage_AboutAuthor()
{
    TextColour(DEFAULT_COLOUR);
    system("cls");

    printf("\n About author:");
    printf("\n\n Name: Pawel");
    printf("\n Surname: Kurpiewski");
    printf("\n Student's number: 198203");
    printf("\n\n Press 'Esc' to back to the main menu.");

    while (_getch() != ESC_KEY) {}
    system("cls");
}

void PrintPage_HallOfFame()
{
    system("cls");
    PrintBackgammonHeader();
    gotoxy(0, 8);
    FILE* file = fopen("HallOfFame.txt", "r");
    if (file != NULL)
    {
        char line[100];
        fseek(file, 13, SEEK_SET);
        int i = 1;
        while (fscanf(file, "%s", line) > 0)
        {
            TextColour(i == 1 ? 96 : (i == 2 ? 143 : (i == 3 ? 223 : DEFAULT_COLOUR)));
            printf("%d.", i);
            TextColour(DEFAULT_COLOUR);
            printf(" %s - ", line);
            fscanf(file, "%s", line);
            printf("%s points\n", line);
            i++;
        }
        fclose(file);
    }

}
int PrintPage_QuitGame()
{
    int pos = 0;
    int x = 0;
    int y = 0;
    TextColour(DEFAULT_COLOUR);
    system("cls");
    PrintBackgammonHeader();
    gotoxy(10, 10);
    printf("Are you sure?");

    while (true)
    {
        gotoxy(10, 12);
        if (pos == 0)
        {
            TextColour(112);
        }
        else
        {
            TextColour(DEFAULT_COLOUR);
        }
        printf("No");
        gotoxy(10, 13);
        if (pos == 1)
        {
            TextColour(112);
        }
        else
        {
            TextColour(DEFAULT_COLOUR);
        }
        printf("Yes");

        x = _getch();

        switch (x)
        {
        case 224:
            y = _getch();
            if (y == 72 && pos != 0)
            {
                pos--;
            }
            else if (y == 80 && pos != 1)
            {
                pos++;
            }
            break;
        case '\r':
            return pos;
            break;
        }
    }
}

FileType FileSaveType(const char* fileName)
{
    FILE* file = fopen(fileName, "r");
    char line[10];
    fscanf_s(file, "%s", line);
    fclose(file);
    if (line == "STATUS")
    {
        return SAVE_BOARD_STATUS;
    }
    else
    {
        return SAVE_STEP_BY_STEP;
    }
}

void PrintPage_Replay1(Game* g, char b[])
{
    g->Dice[0].Number = b[3] - '0';
    g->Dice[0].PossibleUses = b[5] - '0';
    g->Dice[1].Number = b[11] - '0';
    g->Dice[1].PossibleUses = b[13] - '0';
    g->NowTurn = b[19] == 'B' ? BLACK : WHITE;
}
void PrintPage_Replay(Game* g, const char fN[])
{
    FILE* f = fopen(fN, "r");
    char b[29];
    while (fscanf(f, "%s", b) > 0)
    {
        PrintPage_Replay1(g, b);
        char s = b[27];
        int fr = 10 * (b[21] - '0') + (b[22] - '0'), to = 10 * (b[25] - '0') + b[26] - '0';
        Point* pf = &g->Points[fr - 1],* pt = &g->Points[to - 1];
        int* pfN = &pf->NOC,* ptN = &pt->NOC;
        Colour* n = &g->NowTurn;
        if (fr == 99)
            g->Bar[*n == BLACK ? 0 : 1].NOC--;
        else
        {
            (*pfN)--;
            if (*pfN == 0)
                pf->CC = NONE;
        }
        if (to == 0)
            g->Courts[*n == BLACK ? 0 : 1].NOC++;
        else
        {
            (*ptN)++;
            pt->CC = *n;
        }
        if (s == '*')
        {
            (*ptN)--;
            g->Bar[*n == BLACK ? 1 : 0].NOC++;
        }
        Game_PrintBoardGame(g);
        char o = _getch();
    }
    Game_PrintMessage("END OF REPLAY!");
    fclose(f);
    Sleep(3000);
}

void PrintPage_LoadFromFileOpt(Game* game, char b[100])
{
    system("cls");
    PrintBackgammonHeader();
    gotoxy(0, 8);
    printf("Your savefiles:\n");
    system("dir \S*.txt /b");
    printf("\n >");
    scanf("%s", b);

    *game = Game_InitFromFile(b);
    system("cls");
    Game_PrintBoardGame(game);
    Game_RealGame(game);
    Game_PrintBoardGame(game);
}

void MainMenu_ChosenOption(int pos)
{
    char b[100]{};
    Game g;
    FILE* f;
    switch (pos)
    {
    case 0:
        f = fopen("Replay02.txt", "w");
        fclose(f);
        system("cls");
        g = Game_Init();
        Game_StartGame(&g);
        system("cls");
        PrintBackgammonHeader();
        break;
    case 1:
        system("cls");
        g = Game_Init();
        PrintPage_Replay(&g, "Replay02.txt");
        system("cls");
        PrintBackgammonHeader();
        break;
    case 2:
        //char buf[100];
        PrintPage_LoadFromFileOpt(&g, b);
        system("cls");
        PrintBackgammonHeader();
        break;
    case 3:
        PrintPage_HallOfFame();
        _getch();
        system("cls");
        PrintBackgammonHeader();
        break;
    case 4:
        PrintPage_AboutAuthor();
        PrintBackgammonHeader();
        break;
    case 5:
        if (PrintPage_QuitGame())
            return;
    }
}
void MainMenu()
{
    TextColour(DEFAULT_COLOUR);
    PrintBackgammonHeader();
    int pos = 0;
    int x = 0;
    int y = 0;
    const char* options[] = { "Start a new game", "Watch replay", "Continue from save", "Hall Of Fame", "About author", "Quit game"};

    while (true)
    { // 224 72 , 224 80

        switch (x)
        {
        case 224:
            y = _getch();
            if (y == 72 && pos != 0)
            {
                pos--;
            }
            else if (y == 80 && pos != sizeof(options) / sizeof(options[0]) - 1)
            {
                pos++;
            }
            break;
        case '\r':
            MainMenu_ChosenOption(pos);
        }

        for (int i = 0; i < sizeof(options) / sizeof(options[0]); i++)
        {
            gotoxy(10, 10 + i);
            TextColour(pos == i ? 112 : DEFAULT_COLOUR);
            printf(options[i]);
        }
        x = _getch();
    }
}

void TestColour()
{
    for (int i = 0; i < 255; i++)
    {
        TextColour(i);
        printf("%d: #### ()()\n", i);
    }
}

int main()
{
    setlocale(LC_ALL, "en_US.UNICODE");
    //setlocale(LC_ALL, "pl_PL");
    srand(time(NULL));

    MainMenu();
    //TestColour();
    gotoxy(0, 25);

	return 0;
}