#include <raylib.h>

/* Ventana */
#define ANCHO 800
#define ALTO  600

#define NAVE_ANCHO 20
#define NAVE_ALTO  20
#define NAVE_Y     (ALTO - 40)
#define NAVE_VEL   8

#define MAX_DISPAROS 10
#define DISPARO_VEL  8

typedef struct
{
    float x, y;
    bool activo;
} Disparo;

typedef struct
{
    int naveX;
    Disparo disparos[MAX_DISPAROS];
} Partida;

/* Empieza una partida desde cero: primer nivel, vidas llenas, 0 puntos */
void nuevaPartida(Partida *p)
{
    p->naveX = (ANCHO - NAVE_ANCHO) / 2;

    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        p->disparos[i].activo = false;
        p->disparos[i].x = 0;
        p->disparos[i].y = 0;
    }
}

void dibujarJuego(const Partida *p)
{
    BeginDrawing();
    ClearBackground(BLACK);
    
    DrawRectangle(p->naveX, NAVE_Y, NAVE_ANCHO, NAVE_ALTO, SKYBLUE);

    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        if (p->disparos[i].activo)
        {
            DrawCircle(p->disparos[i].x, p->disparos[i].y, 3, RED);
        }
    }

    EndDrawing();
}

void actualizarJuego(Partida *p)
{
    if (IsKeyDown(KEY_LEFT))
        p->naveX -= NAVE_VEL;
    if (IsKeyDown(KEY_RIGHT))
        p->naveX += NAVE_VEL;
    if (IsKeyPressed(KEY_SPACE))
    {
        for (int i = 0; i < MAX_DISPAROS; i++)
        {
            if (!p->disparos[i].activo)
            {
                p->disparos[i].activo = true;
                p->disparos[i].x = p->naveX + NAVE_ANCHO / 2;
                p->disparos[i].y = NAVE_Y;
                break;
            }
        }
    }

    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        if (p->disparos[i].activo)
        {
            p->disparos[i].y -= DISPARO_VEL;
            if (p->disparos[i].y < 0)
                p->disparos[i].activo = false;
        }
    }

    /* Evita que la nave se salga de la ventana */
    if (p->naveX < 0)
        p->naveX = 0;
    if (p->naveX > ANCHO - NAVE_ANCHO)
        p->naveX = ANCHO - NAVE_ANCHO;
}   

int main(void)
{
    InitWindow(ANCHO, ALTO, "Plaga Galáctica");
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