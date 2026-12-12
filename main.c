#include <raylib.h>

/* Ventana */
#define ANCHO 800
#define ALTO  600

#define NAVE_ANCHO 20
#define NAVE_ALTO  20
#define NAVE_Y     (ALTO - 40)

typedef struct
{ 
    int naveX;
} Partida;

/* Empieza una partida desde cero: primer nivel, vidas llenas, 0 puntos */
void nuevaPartida(Partida *p)
{
    p->naveX = (ANCHO - NAVE_ANCHO) / 2;
}

void dibujarJuego(const Partida *p)
{
    BeginDrawing();
    ClearBackground(BLACK);
    
    DrawRectangle(p->naveX, NAVE_Y, NAVE_ANCHO, NAVE_ALTO, SKYBLUE);

    EndDrawing();
}

void actualizarJuego(Partida *p)
{
    if (IsKeyDown(KEY_LEFT))
        p->naveX -= 5;
    if (IsKeyDown(KEY_RIGHT))
        p->naveX += 5;

    /* Evita que la nave se salga de la ventana */
    if (p->naveX < 0)
        p->naveX = 0;
    if (p->naveX > ANCHO - NAVE_ANCHO)
        p->naveX = ANCHO - NAVE_ANCHO;
}   

int main(void)
{
    InitWindow(ANCHO, ALTO, "Plaga galactica");
    SetTargetFPS(60);

    Partida partida;
    nuevaPartida(&partida);

    while (!WindowShouldClose())
    {
        actualizarJuego(&partida);
        dibujarJuego(&partida);
    }

    CloseWindow();
    return 0;
}