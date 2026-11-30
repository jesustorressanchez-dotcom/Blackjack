#include <raylib.h>
#include <time.h>
#include <stdlib.h>
typedef struct
{
    int status;       // encargado de validar si el jugador ya perdio
    int cart[11];     // Cartas que tiene
    int cant_cartas;  // Cantidad de cartas que tiene en la mano
    int dinero;       // Dinero actual
    int total_cartas; // Suma de las cartas que lleva

} sTjug;

int recibir_cartas(int disp[]);
void dar_carta(sTjug *jugador, int disp[]);

int main(void)
{
    sTjug humano = {0};
    sTjug bot = {0};
    srand(time(NULL));
    humano.dinero = 10;
    bot.dinero = 5;
    humano.status = 1;
    int disponible[11] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

    Rectangle btnPedir = {200, 380, 160, 50};
    Rectangle btnPlantarse = {440, 380, 160, 50};

    dar_carta(&humano, disponible);
    dar_carta(&humano, disponible);

    dar_carta(&bot, disponible);
    dar_carta(&bot, disponible);
    InitWindow(800, 600, "BLACKJACK PRO O COMO VERGAS SE LLAME");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        if (humano.status == 1)
        {
            if (CheckCollisionPointRec(mouse, btnPedir) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                dar_carta(&humano, disponible);
            }
            else
            {
                if (CheckCollisionPointRec(mouse, btnPlantarse) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    humano.status = 0;
                    while (bot.total_cartas < 17)
                    {
                        dar_carta(&bot, disponible);
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("BLACK JACK", 330, 280, 20, GREEN);

        // Cartas del Bot (arriba)
        for (int i = 0; i < bot.cant_cartas; i++)
        {
            if (i == 0 && humano.status == 1)
                DrawText("[?]", 50 + (i * 60), 60, 25, RED);
            else
                DrawText(TextFormat("[%d]", bot.cart[i]), 50 + (i * 60), 60, 25, RED);
        }

        if (humano.status == 1)
        {
            DrawText(TextFormat("Suma Bot: ? + %d", bot.total_cartas - bot.cart[0]), 310, 130, 20, GREEN);
        }
        else
        {
            DrawText(TextFormat("Suma Bot: %d", bot.total_cartas), 310, 130, 20, GREEN);
        }

        // Cartas del Humano (abajo)
        for (int i = 0; i < humano.cant_cartas; i++)
        {
            Color colorCarta = (i == 0) ? SKYBLUE : YELLOW; // Azul = tu carta secreta
            DrawText(TextFormat("[%d]", humano.cart[i]), 50 + (i * 60), 490, 25, colorCarta);
        }
        DrawText(TextFormat("Suma total: %d", humano.total_cartas), 330, 560, 20, GREEN);
        
        if (humano.status == 1)
        {
            DrawRectangleLinesEx(btnPedir, 2, GREEN);
            DrawText("PEDIR", btnPedir.x + 45, btnPedir.y + 15, 20, GREEN);

            DrawRectangleLinesEx(btnPlantarse, 2, RED);
            DrawText("PLANTARSE", btnPlantarse.x + 20, btnPlantarse.y + 15, 20, RED);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

int recibir_cartas(int disp[])
{
    int quedan_cartas = 0;
    for (int i = 0; i < 11; i++)
    {
        if (disp[i] == 1)
        {
            quedan_cartas = 1;
            break;
        }
    }
    if (quedan_cartas == 0)
    {
        return -1;
    }
    int indice;
    do
    {
        indice = rand() % 11;
    } while (disp[indice] == 0);

    disp[indice] = 0;
    return indice + 1;
}

void dar_carta(sTjug *jugador, int disp[])
{
    int carta = recibir_cartas(disp);
    if (carta != -1 && jugador->cant_cartas < 11)
    {
        jugador->cart[jugador->cant_cartas] = carta;
        jugador->cant_cartas++;
        jugador->total_cartas += carta;
    }
}

void comodines()
{
}