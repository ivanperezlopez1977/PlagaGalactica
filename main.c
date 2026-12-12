#include <raylib.h>
#include <math.h>     /* sinf, cosf, sqrtf, fabsf, fminf */

/* Ventana */
#define ANCHO 800
#define ALTO  600

#define NUM_NIVELES 3

#define NAVE_ANCHO 20
#define NAVE_ALTO  (NAVE_ANCHO * 0.866f)   /* √3/2 ≈ 0.866 */
#define NAVE_VEL   8

#define MAX_DISPAROS 10
#define DISPARO_VEL  8

#define MAX_ENEMIGOS  8
#define ENEMIGO_ANCHO (SPRITE_COLS * PIXEL)    /* 30 */
#define ENEMIGO_ALTO  (SPRITE_FILAS * PIXEL)   /* 21 */
#define ENEMIGO_VEL   2
#define HUECO_ENEMIGOS 10
#define ANCHO_FILA     (MAX_ENEMIGOS * ENEMIGO_ANCHO + (MAX_ENEMIGOS - 1) * HUECO_ENEMIGOS)
#define MARGEN_FILA    ((ANCHO - ANCHO_FILA) / 2)

#define MAX_BOMBAS 20
#define BOMBA_VEL  4

/* Sprite del marciano: cada 'X' es un pixel gordo de PIXEL x PIXEL */
#define SPRITE_COLS  10
#define SPRITE_FILAS 7
#define PIXEL        3

static const char *SPRITE_MARCIANO[SPRITE_FILAS] = {
    "...XXXX...",
    ".XXXXXXXX.",
    "XX.XXXX.XX",
    "XXXXXXXXXX",
    "..XX..XX..",
    ".XX.XX.XX.",
    "XX......XX",
};

typedef enum { JUGANDO, GAME_OVER } Estado;

typedef struct
{
    float x, y;
    bool activo;
} Enemigo;

typedef struct
{
    float x, y;
    bool activo;
} Disparo;

typedef struct
{
    Estado estado;
    int naveX;
    int naveY;
    Disparo disparos[MAX_DISPAROS];
    Enemigo enemigos[MAX_ENEMIGOS];
    Disparo bombas[MAX_BOMBAS];
    int nivel;
    int vidas;
    int puntuacion;
} Partida;

static void dibujarMarciano(float x, float y, Color color)
{
    for (int f = 0; f < SPRITE_FILAS; f++)
    {
        for (int c = 0; c < SPRITE_COLS; c++)
        {
            if (SPRITE_MARCIANO[f][c] == 'X')
                DrawRectangle((int)x + c * PIXEL, (int)y + f * PIXEL,
                              PIXEL, PIXEL, color);
        }
    }
}

static void moverNave(Partida *p)
{
    if (IsKeyDown(KEY_LEFT))
        p->naveX -= NAVE_VEL;
    if (IsKeyDown(KEY_RIGHT))
        p->naveX += NAVE_VEL;

    /* Evita que la nave se salga de la ventana */
    if (p->naveX < 0)
        p->naveX = 0;
    if (p->naveX > ANCHO - NAVE_ANCHO)
        p->naveX = ANCHO - NAVE_ANCHO;
}

static void disparar(Partida *p)
{
    if (IsKeyPressed(KEY_SPACE))
    {
        for (int i = 0; i < MAX_DISPAROS; i++)
        {
            if (!p->disparos[i].activo)
            {
                p->disparos[i].activo = true;
                p->disparos[i].x = p->naveX + NAVE_ANCHO / 2;
                p->disparos[i].y = p->naveY;
                break;
            }
        }
    }
}

static void soltarBombas(Partida *p)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (!p->enemigos[i].activo)
            continue;

        if (GetRandomValue(1, 200) != 1)
            continue;               /* este fotograma, este enemigo no dispara */

        /* Buscar una bomba libre en p->bombas y colocarla
           en el centro de la parte de abajo del enemigo:
             x = enemigo.x + ENEMIGO_ANCHO / 2
             y = enemigo.y + ENEMIGO_ALTO              */
        for (int j = 0; j < MAX_BOMBAS; j++)
        {
            if (!p->bombas[j].activo)
            {
                p->bombas[j].activo = true;
                p->bombas[j].x = p->enemigos[i].x + ENEMIGO_ANCHO / 2;
                p->bombas[j].y = p->enemigos[i].y + ENEMIGO_ALTO;
                break;  /* ya hemos colocado la bomba, no hace falta seguir buscando */
            }
        }
    }
}

static void moverBombas(Partida *p)
{
    for (int i = 0; i < MAX_BOMBAS; i++)
    {
        if (p->bombas[i].activo)
        {
            p->bombas[i].y += BOMBA_VEL;

            /* Desactiva la bomba si sale de la pantalla */
            if (p->bombas[i].y > ALTO)
                p->bombas[i].activo = false;
        }
    }
}

static void moverDisparos(Partida *p)
{
    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        if (p->disparos[i].activo)
        {
            p->disparos[i].y -= DISPARO_VEL;

            /* Desactiva el disparo si sale de la pantalla */
            if (p->disparos[i].y < 0)
                p->disparos[i].activo = false;
        }
    }
}

static void crearOleada(Partida *p)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        p->enemigos[i].activo = true;
        p->enemigos[i].x = (i * (ENEMIGO_ANCHO + HUECO_ENEMIGOS)) + MARGEN_FILA;
        p->enemigos[i].y = 50;  /* fila única, a 50 píxeles del borde superior */
    }
}

static void moverEnemigos(Partida *p)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (p->enemigos[i].activo)
        {
            p->enemigos[i].y += ENEMIGO_VEL;

            if (p->enemigos[i].y > ALTO)
                p->enemigos[i].y = -ENEMIGO_ALTO;
        }
    }
}

static void comprobarImpactos(Partida *p)
{
    for (int i = 0; i < MAX_BOMBAS; i++)
    {
        if (!p->bombas[i].activo)
            continue;

        if (p->bombas[i].x >= p->naveX &&
            p->bombas[i].x <= p->naveX + NAVE_ANCHO &&
            p->bombas[i].y >= p->naveY &&
            p->bombas[i].y <= p->naveY + NAVE_ALTO)
        {
            p->bombas[i].activo = false;
            p->vidas--;

            if (p->vidas <= 0)
                p->estado = GAME_OVER;
        }
    }
}

static void comprobarColisiones(Partida *p)
{
    for(int i = 0; i < MAX_DISPAROS; i++)
    {
        if (p->disparos[i].activo)
        {
            for (int j = 0; j < MAX_ENEMIGOS; j++)
            {
                if (p->enemigos[j].activo)
                {
                    /* Comprobación de colisión: si el disparo está dentro del rectángulo del enemigo */
                    if (p->disparos[i].x >= p->enemigos[j].x &&
                        p->disparos[i].x <= p->enemigos[j].x + ENEMIGO_ANCHO &&
                        p->disparos[i].y >= p->enemigos[j].y &&
                        p->disparos[i].y <= p->enemigos[j].y + ENEMIGO_ALTO)
                    {
                        /* Colisión detectada: desactiva el disparo y el enemigo */
                        p->disparos[i].activo = false;
                        p->enemigos[j].activo = false;
                        p->puntuacion += 10; /* Incrementa la puntuación */
                        break; /* Salir del bucle de enemigos, ya que el disparo ha sido destruido */
                    }
                }
            }
        }
    }
}

static bool quedanEnemigos(const Partida *p)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (p->enemigos[i].activo)
            return true;    /* en cuanto encontramos uno, ya sabemos la respuesta */
    }
    return false;           /* hemos mirado todos y ninguno está activo */
}

static void actualizarJuego(Partida *p)
{
    moverNave(p);
    disparar(p);
    soltarBombas(p);
    moverDisparos(p);
    moverBombas(p);
    moverEnemigos(p);
    comprobarColisiones(p);
    comprobarImpactos(p);

    if (!quedanEnemigos(p))
    {
        crearOleada(p); /* Si no quedan enemigos, crea una nueva oleada */
    }
}

void dibujarJuego(const Partida *p)
{
    BeginDrawing();
    ClearBackground(BLACK);
    
    DrawTriangle(
    (Vector2){ p->naveX + NAVE_ANCHO / 2.0f, p->naveY },             /* punta (arriba)      */
    (Vector2){ p->naveX,                     p->naveY + NAVE_ALTO }, /* abajo a la izquierda */
    (Vector2){ p->naveX + NAVE_ANCHO,        p->naveY + NAVE_ALTO }, /* abajo a la derecha   */
    SKYBLUE);

    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        if (p->disparos[i].activo)
        {
            DrawCircle(p->disparos[i].x, p->disparos[i].y, 3, RED);
        }
    }

    for (int i = 0; i < MAX_BOMBAS; i++)
    {
        if (p->bombas[i].activo)
        {
            DrawCircle(p->bombas[i].x, p->bombas[i].y, 3, YELLOW);
        }
    }

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (p->enemigos[i].activo)
        {
            dibujarMarciano(p->enemigos[i].x, p->enemigos[i].y, GREEN);
        }
    }

    DrawText(TextFormat("Nivel: %d/%d   Vidas: %d   Puntos: %d",
        p->nivel + 1, NUM_NIVELES, p->vidas, p->puntuacion),
        10, 10, 20, WHITE);

    if (p->estado == GAME_OVER)
    {
        DrawText("GAME OVER", ANCHO / 2 - MeasureText("GAME OVER", 40) / 2, ALTO / 2 - 20, 40, RED);
        DrawText("Pulsa ENTER para volver a jugar", ANCHO / 2 - MeasureText("Pulsa ENTER para volver a jugar", 20) / 2, ALTO / 2 + 20, 20, WHITE);
    }

    EndDrawing();
}

void nuevaPartida(Partida *p)
{
    p->estado = JUGANDO;

    p->naveX = (ANCHO - NAVE_ANCHO) / 2;
    p->naveY = ALTO - NAVE_ALTO - 10;

    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        p->disparos[i].activo = false;
        p->disparos[i].x = 0;
        p->disparos[i].y = 0;
    }

    for(int i =0; i< MAX_BOMBAS; i++)
    {
        p->bombas[i].activo = false;
        p->bombas[i].x = 0;
        p->bombas[i].y = 0;
    }

    p->nivel = 0;
    p->vidas = 3;   
    p->puntuacion = 0;

    crearOleada(p);
}

int main(void)
{
    InitWindow(ANCHO, ALTO, "Plaga Galáctica");
    SetTargetFPS(60);

    Partida partida;
    nuevaPartida(&partida);

    while (!WindowShouldClose())
    {
        if (partida.estado == JUGANDO)
            actualizarJuego(&partida);
        else if (IsKeyPressed(KEY_ENTER))
            nuevaPartida(&partida);

        dibujarJuego(&partida);
    }

    CloseWindow();
    return 0;
}