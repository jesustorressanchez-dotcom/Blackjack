#include "raylib.h"
#include <time.h>
#include <stdlib.h>

// --- CONSTANTES DE CONFIGURACIÓN ---
#define ANCHO_PANTALLA 1280
#define ALTO_PANTALLA 720
#define FPS_OBJETIVO 60

#define ANCHO_BOTON 280.0f
#define ALTO_BOTON 60.0f
#define ESPACIO_BOTONES 22.0f
#define TAMANO_FUENTE_BOTON 28

// --- ESTRUCTURAS DE DATOS ---
typedef enum {
    ESTADO_MENU,
    ESTADO_JUGANDO,
    ESTADO_SALIR
} EstadoJuego;

typedef struct {
    Rectangle limites;
    const char *etiqueta;
    Color colorBase;
    Color colorResaltado;
    bool estaEncima;
} Boton;

typedef struct {
    int status;       // 1 = turno activo, 0 = se plantó o se pasó de 21
    int cart[11];     // Cartas que tiene
    int cant_cartas;  // Cantidad de cartas en la mano
    int dinero;       // Dinero actual
    int total_cartas; // Suma de las cartas que lleva
} sTjug;

typedef struct {
    EstadoJuego estado;
    Texture2D fondoMenu;
    Boton botonJugar;
    Boton botonSalir;

    // Datos de la partida (antes en juegoC.cpp)
    sTjug humano;
    sTjug bot;
    int disponible[11];
    Rectangle btnPedir;
    Rectangle btnPlantarse;
} Juego;

// --- PROTOTIPOS DE FUNCIONES ---
void EjecutarJuego(void);
void InicializarJuego(Juego *juego);
void ActualizarJuego(Juego *juego);
void DibujarJuego(const Juego *juego);
void CerrarJuego(Juego *juego);

Boton CrearBoton(float x, float y, float ancho, float alto, const char *etiqueta, Color base, Color resaltado);
bool ActualizarBoton(Boton *boton, Vector2 posicionRaton);
void DibujarBoton(const Boton *boton, int tamanoFuente);

void ActualizarMenu(Juego *juego);
void DibujarMenu(const Juego *juego);

void IniciarPartida(Juego *juego);
void ActualizarPartida(Juego *juego);
void DibujarPartida(const Juego *juego);
int recibir_cartas(int disp[]);
void dar_carta(sTjug *jugador, int disp[]);
void comodines(void);

// --- PUNTO DE ENTRADA ---
int main(void) {
    EjecutarJuego();
    return 0;
}

// --- CICLO DE VIDA PRINCIPAL ---
void EjecutarJuego(void) {
    Juego juego;
    InicializarJuego(&juego);

    while (!WindowShouldClose() && juego.estado != ESTADO_SALIR) {
        ActualizarJuego(&juego);
        DibujarJuego(&juego);
    }

    CerrarJuego(&juego);
}

void InicializarJuego(Juego *juego) {
    srand((unsigned int)time(NULL));

    InitWindow(ANCHO_PANTALLA, ALTO_PANTALLA, "The Goat Blackjack");
    ChangeDirectory(GetApplicationDirectory());
    SetTargetFPS(FPS_OBJETIVO);
    SetExitKey(KEY_NULL);

    juego->estado = ESTADO_MENU;
    juego->fondoMenu = LoadTexture("imgMenu.png");

    float centroX = (ANCHO_PANTALLA - ANCHO_BOTON) / 2.0f;
    float inicioY = ALTO_PANTALLA * 0.62f;

    Color rojoBase = { 135, 20, 28, 240 };
    Color rojoResaltado = { 185, 35, 45, 255 };
    Color grisBase = { 45, 45, 52, 240 };
    Color grisResaltado = { 75, 75, 85, 255 };

    juego->botonJugar = CrearBoton(centroX, inicioY, ANCHO_BOTON, ALTO_BOTON, "JUGAR", rojoBase, rojoResaltado);
    juego->botonSalir = CrearBoton(centroX, inicioY + ALTO_BOTON + ESPACIO_BOTONES, ANCHO_BOTON, ALTO_BOTON, "SALIR", grisBase, grisResaltado);

    juego->humano.dinero = 10;
    juego->bot.dinero = 5;
}

void ActualizarJuego(Juego *juego) {
    switch (juego->estado) {
        case ESTADO_MENU:
            ActualizarMenu(juego);
            break;
        case ESTADO_JUGANDO:
            ActualizarPartida(juego);
            break;
        case ESTADO_SALIR:
            break;
    }
}

void DibujarJuego(const Juego *juego) {
    BeginDrawing();
        switch (juego->estado) {
            case ESTADO_MENU:
                DibujarMenu(juego);
                break;
            case ESTADO_JUGANDO:
                DibujarPartida(juego);
                break;
            case ESTADO_SALIR:
                break;
        }
    EndDrawing();
}

void CerrarJuego(Juego *juego) {
    if (juego->fondoMenu.id > 0) {
        UnloadTexture(juego->fondoMenu);
    }
    CloseWindow();
}

// --- COMPONENTE BOTÓN DEL MENÚ ---
Boton CrearBoton(float x, float y, float ancho, float alto, const char *etiqueta, Color base, Color resaltado) {
    Boton boton;
    boton.limites.x = x;
    boton.limites.y = y;
    boton.limites.width = ancho;
    boton.limites.height = alto;
    boton.etiqueta = etiqueta;
    boton.colorBase = base;
    boton.colorResaltado = resaltado;
    boton.estaEncima = false;
    return boton;
}

bool ActualizarBoton(Boton *boton, Vector2 posicionRaton) {
    boton->estaEncima = CheckCollisionPointRec(posicionRaton, boton->limites);
    return boton->estaEncima && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}

void DibujarBoton(const Boton *boton, int tamanoFuente) {
    Color rellenoActual = boton->estaEncima ? boton->colorResaltado : boton->colorBase;
    Color colorBorde = boton->estaEncima ? GOLD : RAYWHITE;

    Rectangle sombra = {
        boton->limites.x + 4.0f,
        boton->limites.y + 4.0f,
        boton->limites.width,
        boton->limites.height
    };
    DrawRectangleRec(sombra, Fade(BLACK, 0.75f));

    DrawRectangleRec(boton->limites, rellenoActual);
    DrawRectangleLinesEx(boton->limites, 3.0f, colorBorde);

    int anchoTexto = MeasureText(boton->etiqueta, tamanoFuente);
    int textoX = (int)(boton->limites.x + (boton->limites.width - anchoTexto) / 2.0f);
    int textoY = (int)(boton->limites.y + (boton->limites.height - tamanoFuente) / 2.0f);

    DrawText(boton->etiqueta, textoX + 2, textoY + 2, tamanoFuente, BLACK);
    DrawText(boton->etiqueta, textoX, textoY, tamanoFuente, RAYWHITE);
}

// --- PANTALLA DE MENÚ ---
void ActualizarMenu(Juego *juego) {
    Vector2 posicionRaton = GetMousePosition();

    if (ActualizarBoton(&juego->botonJugar, posicionRaton)) {
        IniciarPartida(juego);
        juego->estado = ESTADO_JUGANDO;
    }

    if (ActualizarBoton(&juego->botonSalir, posicionRaton)) {
        juego->estado = ESTADO_SALIR;
    }
}

void DibujarMenu(const Juego *juego) {
    ClearBackground(BLACK);

    if (juego->fondoMenu.id > 0) {
        Rectangle origenTextura = { 0.0f, 0.0f, (float)juego->fondoMenu.width, (float)juego->fondoMenu.height };
        Rectangle destinoPantalla = { 0.0f, 0.0f, (float)ANCHO_PANTALLA, (float)ALTO_PANTALLA };
        Vector2 pivote = { 0.0f, 0.0f };
        DrawTexturePro(juego->fondoMenu, origenTextura, destinoPantalla, pivote, 0.0f, WHITE);
    } else {
        DrawText("ERROR: No se encontro imgMenu.png", 20, 20, 20, RED);
    }

    DibujarBoton(&juego->botonJugar, TAMANO_FUENTE_BOTON);
    DibujarBoton(&juego->botonSalir, TAMANO_FUENTE_BOTON);
}

// --- PANTALLA Y LÓGICA DE BLACKJACK ---
void IniciarPartida(Juego *juego) {
    int dineroHumano = juego->humano.dinero;
    int dineroBot = juego->bot.dinero;

    sTjug vacio = { 0 };
    juego->humano = vacio;
    juego->bot = vacio;

    juego->humano.dinero = dineroHumano;
    juego->bot.dinero = dineroBot;
    juego->humano.status = 1;

    for (int i = 0; i < 11; i++) {
        juego->disponible[i] = 1;
    }

    juego->btnPedir.x = 430.0f;
    juego->btnPedir.y = 500.0f;
    juego->btnPedir.width = 180.0f;
    juego->btnPedir.height = 55.0f;

    juego->btnPlantarse.x = 670.0f;
    juego->btnPlantarse.y = 500.0f;
    juego->btnPlantarse.width = 180.0f;
    juego->btnPlantarse.height = 55.0f;

    dar_carta(&juego->humano, juego->disponible);
    dar_carta(&juego->humano, juego->disponible);

    dar_carta(&juego->bot, juego->disponible);
    dar_carta(&juego->bot, juego->disponible);
}

void ActualizarPartida(Juego *juego) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        juego->estado = ESTADO_MENU;
        return;
    }

    Vector2 mouse = GetMousePosition();
    if (juego->humano.status == 1) {
        if (CheckCollisionPointRec(mouse, juego->btnPedir) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            dar_carta(&juego->humano, juego->disponible);
            if (juego->humano.total_cartas >= 21) {
                juego->humano.status = 0;
            }
        } else if (CheckCollisionPointRec(mouse, juego->btnPlantarse) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            juego->humano.status = 0;
        }
    }
}

void DibujarPartida(const Juego *juego) {
    ClearBackground(BLACK);

    DrawText("Presiona ESC para volver al menu", 20, 20, 20, GRAY);
    DrawText("BLACK JACK", 560, 320, 28, GREEN);

    DrawText(TextFormat("Bot - Suma visible: %d + ?", juego->bot.cart[0]), 500, 140, 24, GREEN);
    DrawText(TextFormat("Primera carta: %d", juego->humano.cart[0]), 60, 80, 22, RED);
    DrawText(TextFormat("Dinero: $%d", juego->humano.dinero), 60, 115, 22, GOLD);
    DrawText(TextFormat("Suma total: %d", juego->humano.total_cartas), 555, 610, 26, GREEN);

    if (juego->humano.status == 1) {
        DrawRectangleLinesEx(juego->btnPedir, 2, GREEN);
        DrawText("PEDIR", (int)juego->btnPedir.x + 52, (int)juego->btnPedir.y + 17, 22, GREEN);

        DrawRectangleLinesEx(juego->btnPlantarse, 2, RED);
        DrawText("PLANTARSE", (int)juego->btnPlantarse.x + 25, (int)juego->btnPlantarse.y + 17, 22, RED);
    } else {
        DrawText("Turno finalizado (ESC para volver al lobby)", 440, 515, 20, YELLOW);
    }
}

int recibir_cartas(int disp[]) {
    int quedan_cartas = 0;
    for (int i = 0; i < 11; i++) {
        if (disp[i] == 1) {
            quedan_cartas = 1;
            break;
        }
    }
    if (quedan_cartas == 0) {
        return -1;
    }

    int indice;
    do {
        indice = rand() % 11;
    } while (disp[indice] == 0);

    disp[indice] = 0;
    return indice + 1;
}

void dar_carta(sTjug *jugador, int disp[]) {
    int carta = recibir_cartas(disp);
    if (carta != -1 && jugador->cant_cartas < 11) {
        jugador->cart[jugador->cant_cartas] = carta;
        jugador->cant_cartas++;
        jugador->total_cartas += carta;
    }
}

void comodines(void) 
{
    
}