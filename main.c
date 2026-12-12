#include <raylib.h>
#include <math.h>     /* sinf, cosf, sqrtf, fabsf, fminf */

/* Ventana */
#define ANCHO 800
#define ALTO  600

#define NUM_NIVELES 3

#define NAVE_ANCHO 20
#define NAVE_ALTO  (NAVE_ANCHO * 0.866f)   /* √3/2 ≈ 0.866 */
#define NAVE_Y     (ALTO - 40)
#define NAVE_VEL   8

#define MAX_DISPAROS 10
#define DISPARO_VEL  8

#define MAX_ENEMIGOS  8
#define ENEMIGO_ANCHO 30
#define ENEMIGO_ALTO  20
#define ENEMIGO_VEL   2
#define HUECO_ENEMIGOS 10
#define ANCHO_FILA     (MAX_ENEMIGOS * ENEMIGO_ANCHO + (MAX_ENEMIGOS - 1) * HUECO_ENEMIGOS)
#define MARGEN_FILA    ((ANCHO - ANCHO_FILA) / 2)

#define MAX_BOMBAS 20
#define BOMBA_VEL  4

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
    int naveX;
    Disparo disparos[MAX_DISPAROS];
    Enemigo enemigos[MAX_ENEMIGOS];
    Disparo bombas[MAX_BOMBAS];
    int nivel;
    int vidas;
    int puntuacion;
} Partida;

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
                p->disparos[i].y = NAVE_Y;
                break;
            }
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
    moverDisparos(p);
    moverEnemigos(p);
    comprobarColisiones(p);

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
    (Vector2){ p->naveX + NAVE_ANCHO / 2.0f, NAVE_Y },             /* punta (arriba)      */
    (Vector2){ p->naveX,                     NAVE_Y + NAVE_ALTO }, /* abajo a la izquierda */
    (Vector2){ p->naveX + NAVE_ANCHO,        NAVE_Y + NAVE_ALTO }, /* abajo a la derecha   */
    SKYBLUE);

    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        if (p->disparos[i].activo)
        {
            DrawCircle(p->disparos[i].x, p->disparos[i].y, 3, RED);
        }
    }

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (p->enemigos[i].activo)
        {
            DrawRectangle((int)p->enemigos[i].x, (int)p->enemigos[i].y, ENEMIGO_ANCHO, ENEMIGO_ALTO, GREEN);
        }
    }

    DrawText(TextFormat("Nivel: %d/%d   Vidas: %d   Puntos: %d",
        p->nivel + 1, NUM_NIVELES, p->vidas, p->puntuacion),
        10, 10, 20, WHITE);

    EndDrawing();
}

void nuevaPartida(Partida *p)
{
    p->naveX = (ANCHO - NAVE_ANCHO) / 2;

    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        p->disparos[i].activo = false;
        p->disparos[i].x = 0;
        p->disparos[i].y = 0;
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
        actualizarJuego(&partida);
        dibujarJuego(&partida);
    }

    CloseWindow();
    return 0;
}