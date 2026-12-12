/*
 * Plaga Galáctica en C con raylib
 *
 * Compilar (desde la carpeta del proyecto):
 *
 *   Con make:  make run      (o mingw32-make run desde PowerShell/CMD)
 *
 *   Windows (con MSYS2 UCRT64 en el PATH):
 *     gcc -Wall -Wextra main.c -o plaga.exe -lraylib -lopengl32 -lgdi32 -lwinmm
 *
 *   Linux (con raylib instalado; -lm enlaza la biblioteca matemática):
 *     gcc -Wall -Wextra main.c -o plaga -lraylib -lm
 */

#include <raylib.h>
#include <math.h>     /* sinf, cosf */

/* ------------------------------------------------------------------ */
/*  Constantes                                                        */
/* ------------------------------------------------------------------ */

/* Ventana */
#define ANCHO 800
#define ALTO  600

/* Nave */
#define NAVE_ANCHO   20
#define NAVE_ALTO    (NAVE_ANCHO * 0.866f)   /* √3/2 ≈ 0.866: triángulo equilátero */
#define NAVE_VEL     8
#define INVULNERABLE 120                     /* Fotogramas (2 s) sin recibir daño tras un impacto */

/* Disparos de la nave */
#define MAX_DISPAROS 10
#define DISPARO_VEL  8

/* Sprite del marciano: cada 'X' es un píxel gordo de PIXEL x PIXEL */
#define SPRITE_COLS   10
#define SPRITE_FILAS  7
#define PIXEL         3
#define CAMBIO_SPRITE 20                     /* Cada cuántos fotogramas mueve las patas */

/* Formación de enemigos */
#define FILAS_ENEMIGOS    4
#define COLUMNAS_ENEMIGOS 8
#define MAX_ENEMIGOS      (FILAS_ENEMIGOS * COLUMNAS_ENEMIGOS)
#define ENEMIGO_ANCHO     (SPRITE_COLS * PIXEL)    /* 30 */
#define ENEMIGO_ALTO      (SPRITE_FILAS * PIXEL)   /* 21 */
#define HUECO_ENEMIGOS    20                       /* Separación horizontal */
#define HUECO_FILAS       15                       /* Separación vertical   */
#define ANCHO_FILA        (COLUMNAS_ENEMIGOS * ENEMIGO_ANCHO + (COLUMNAS_ENEMIGOS - 1) * HUECO_ENEMIGOS)
#define MARGEN_FILA       ((ANCHO - ANCHO_FILA) / 2)
#define MARGEN_SUPERIOR   60
#define ENEMIGO_VEL       1.0f   /* Velocidad lateral al empezar el primer nivel      */
#define VEL_POR_NIVEL     0.4f   /* Cada nivel empieza un poco más rápido             */
#define VEL_EXTRA         2.5f   /* Lo que acelera la formación al quedar pocos       */
#define BAJADA            15     /* Lo que baja la formación al tocar un borde        */

/* Bombas de los enemigos */
#define MAX_BOMBAS     20
#define BOMBA_VEL      4
#define PROB_BOMBA     700       /* Cada enemigo suelta una bomba 1 vez de cada 700 fotogramas... */
#define PROB_POR_NIVEL 150       /* ...y 150 menos por cada nivel (dispara más a menudo)         */

/* Explosiones y fondo */
#define MAX_PARTICULAS 500
#define MAX_ESTRELLAS  100

/* Partida */
#define VIDAS_INICIALES 3

/* Mensajes */
#define TAM_MENSAJE   60
#define TAM_SUBTITULO 20

/* Sonido */
#define MUESTRAS_POR_SEGUNDO 44100

/* ------------------------------------------------------------------ */
/*  Dibujos                                                           */
/* ------------------------------------------------------------------ */

/* Dos fotogramas del marciano: al alternarlos parece que mueve las patas */
static const char *SPRITE_MARCIANO[2][SPRITE_FILAS] = {
    {
        "...XXXX...",
        ".XXXXXXXX.",
        "XX.XXXX.XX",
        "XXXXXXXXXX",
        "..XX..XX..",
        ".XX.XX.XX.",
        "XX......XX",
    },
    {
        "...XXXX...",
        ".XXXXXXXX.",
        "XX.XXXX.XX",
        "XXXXXXXXXX",
        ".XX.XX.XX.",
        "XX......XX",
        ".XX....XX.",
    },
};

/*
 * Cada nivel es un "dibujo" de FILAS_ENEMIGOS cadenas de COLUMNAS_ENEMIGOS
 * caracteres:
 *   '1' = marciano verde    (10 puntos)
 *   '2' = marciano dorado   (20 puntos)
 *   '3' = marciano magenta  (30 puntos)
 *   '.' = hueco
 */
static const char *NIVELES[][FILAS_ENEMIGOS] = {
    {   /* Nivel 1: una avanzadilla */
        "........",
        "22222222",
        "11111111",
        "11111111",
    },
    {   /* Nivel 2: la formación completa */
        "33333333",
        "22222222",
        "22222222",
        "11111111",
    },
    {   /* Nivel 3: la nave nodriza */
        "3.3333.3",
        "33333333",
        "22322322",
        "22222222",
    },
};

#define NUM_NIVELES ((int)(sizeof(NIVELES) / sizeof(NIVELES[0])))

/* Color de cada tipo de marciano (el índice 0 no se usa) */
static const Color COLOR_TIPO[] = { BLANK, GREEN, GOLD, MAGENTA };

/* ------------------------------------------------------------------ */
/*  Tipos                                                             */
/* ------------------------------------------------------------------ */

typedef enum
{
    JUGANDO,
    NIVEL_SUPERADO,   /* Oleada destruida: esperando ENTER para la siguiente */
    GAME_OVER,
    VICTORIA          /* Superado el último nivel                            */
} Estado;

typedef struct
{
    float x, y;
    bool activo;
    int tipo;         /* 1, 2 o 3: decide el color y los puntos */
} Enemigo;

typedef struct
{
    float x, y;
    bool activo;
} Disparo;

/* Un trocito de explosión: sale volando y se desvanece */
typedef struct
{
    float x, y;
    float velX, velY;
    int vida;         /* Fotogramas que le quedan; 0 = libre */
    int vidaMax;      /* Con cuántos empezó, para calcular la transparencia */
    Color color;
} Particula;

typedef struct
{
    float x, y;
    float vel;        /* Las lejanas van más despacio y brillan menos */
} Estrella;

typedef struct
{
    Estado estado;
    int naveX;
    int naveY;
    int invulnerable;              /* Fotogramas de protección que quedan */
    Disparo disparos[MAX_DISPAROS];
    Enemigo enemigos[MAX_ENEMIGOS];
    int totalEnemigos;             /* Cuántos había al empezar la oleada  */
    int direccion;                 /* 1 = derecha, -1 = izquierda         */
    Disparo bombas[MAX_BOMBAS];
    Particula particulas[MAX_PARTICULAS];
    Estrella estrellas[MAX_ESTRELLAS];
    int fotograma;                 /* Contador para animar los sprites    */
    int nivel;                     /* 0 = primer nivel                    */
    int vidas;
    int puntuacion;
} Partida;

typedef struct
{
    Sound disparo;
    Sound explosion;
    Sound naveTocada;
    Sound nivelSuperado;
    Sound gameOver;
    Sound victoria;
} Sonidos;

/* ------------------------------------------------------------------ */
/*  Sonido                                                            */
/*  No hay archivos .wav: generamos nosotros las muestras (los números */
/*  que dicen dónde está la membrana del altavoz en cada instante).    */
/* ------------------------------------------------------------------ */

/* Convierte un array de muestras en un Sound de raylib y libera el array */
static Sound sonidoDesdeMuestras(short *muestras, int total)
{
    Wave onda = {
        .frameCount = (unsigned int)total,
        .sampleRate = MUESTRAS_POR_SEGUNDO,
        .sampleSize = 16,
        .channels   = 1,
        .data       = muestras,
    };

    Sound sonido = LoadSoundFromWave(onda);   /* Copia los datos a la tarjeta  */
    UnloadWave(onda);                         /* y libera los nuestros (free)  */
    return sonido;
}

/*
 * Pitido "de recreativa": una onda cuadrada cuyo tono va de
 * frecuenciaInicial a frecuenciaFinal (en Hz) durante "duracion" segundos.
 */
static Sound crearSonido(float frecuenciaInicial, float frecuenciaFinal, float duracion)
{
    int total = (int)(MUESTRAS_POR_SEGUNDO * duracion);
    short *muestras = MemAlloc(total * sizeof(short));
    float fase = 0.0f;

    for (int i = 0; i < total; i++)
    {
        float progreso = (float)i / total;
        float frecuencia = frecuenciaInicial + (frecuenciaFinal - frecuenciaInicial) * progreso;

        fase += frecuencia / MUESTRAS_POR_SEGUNDO;
        if (fase >= 1.0f) fase -= 1.0f;

        float valor = (fase < 0.5f) ? 1.0f : -1.0f;
        float volumen = 0.25f * (1.0f - progreso);   /* Se apaga poco a poco */

        muestras[i] = (short)(valor * volumen * 32767);
    }

    return sonidoDesdeMuestras(muestras, total);
}

/*
 * Explosión: ruido aleatorio en lugar de una onda regular.
 * Cada valor al azar se repite durante "paso" muestras; como el paso
 * crece con el tiempo, el ruido empieza siseante y acaba en un retumbar
 * grave, igual que una explosión de verdad.
 */
static Sound crearRuido(float duracion, int pasoInicial, int pasoFinal)
{
    int total = (int)(MUESTRAS_POR_SEGUNDO * duracion);
    short *muestras = MemAlloc(total * sizeof(short));
    float valor = 0.0f;

    for (int i = 0; i < total; i++)
    {
        float progreso = (float)i / total;
        int paso = pasoInicial + (int)((pasoFinal - pasoInicial) * progreso);

        if (i % paso == 0)
            valor = GetRandomValue(-1000, 1000) / 1000.0f;   /* Nuevo valor al azar */

        float volumen = 0.4f * (1.0f - progreso) * (1.0f - progreso);
        muestras[i] = (short)(valor * volumen * 32767);
    }

    return sonidoDesdeMuestras(muestras, total);
}

static Sonidos cargarSonidos(void)
{
    Sonidos s;
    s.disparo       = crearSonido(1200.0f,  300.0f, 0.12f);   /* "Piu" que cae   */
    s.explosion     = crearRuido(0.35f, 2, 40);               /* "Pfff-bum"      */
    s.naveTocada    = crearRuido(0.90f, 4, 120);              /* Explosión larga */
    s.nivelSuperado = crearSonido(440.0f, 1320.0f, 0.60f);    /* Tono que sube   */
    s.gameOver      = crearSonido(300.0f,   60.0f, 1.20f);    /* Caída larga     */
    s.victoria      = crearSonido(330.0f, 1760.0f, 1.00f);    /* Subida larga    */
    return s;
}

static void descargarSonidos(Sonidos *s)
{
    UnloadSound(s->disparo);
    UnloadSound(s->explosion);
    UnloadSound(s->naveTocada);
    UnloadSound(s->nivelSuperado);
    UnloadSound(s->gameOver);
    UnloadSound(s->victoria);
}

/* ------------------------------------------------------------------ */
/*  Explosiones y estrellas                                           */
/* ------------------------------------------------------------------ */

/*
 * Lanza "cantidad" partículas desde (x, y) en direcciones al azar.
 * Igual que los disparos, las partículas son un pool: se usan las libres
 * (vida == 0) y, si no queda ninguna, simplemente no se crean más.
 */
static void crearExplosion(Partida *p, float x, float y, Color color, int cantidad)
{
    int creadas = 0;

    for (int i = 0; i < MAX_PARTICULAS && creadas < cantidad; i++)
    {
        Particula *pt = &p->particulas[i];   /* Puntero para no repetir p->particulas[i] */
        if (pt->vida > 0)
            continue;

        float angulo  = GetRandomValue(0, 359) * DEG2RAD;   /* DEG2RAD lo define raylib     */
        float rapidez = GetRandomValue(5, 40) / 10.0f;      /* De 0,5 a 4 píxeles/fotograma */

        pt->x = x;
        pt->y = y;
        pt->velX = cosf(angulo) * rapidez;
        pt->velY = sinf(angulo) * rapidez;
        pt->vidaMax = GetRandomValue(20, 50);
        pt->vida = pt->vidaMax;
        pt->color = color;
        creadas++;
    }
}

static void moverParticulas(Partida *p)
{
    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        Particula *pt = &p->particulas[i];
        if (pt->vida <= 0)
            continue;

        pt->x += pt->velX;
        pt->y += pt->velY;
        pt->velX *= 0.96f;            /* Rozamiento: van frenando */
        pt->velY *= 0.96f;
        pt->vida--;
    }
}

static void crearEstrellas(Partida *p)
{
    for (int i = 0; i < MAX_ESTRELLAS; i++)
    {
        p->estrellas[i].x = GetRandomValue(0, ANCHO);
        p->estrellas[i].y = GetRandomValue(0, ALTO);
        p->estrellas[i].vel = GetRandomValue(2, 15) / 10.0f;
    }
}

static void moverEstrellas(Partida *p)
{
    for (int i = 0; i < MAX_ESTRELLAS; i++)
    {
        p->estrellas[i].y += p->estrellas[i].vel;
        if (p->estrellas[i].y > ALTO)
        {
            p->estrellas[i].y = 0;                       /* Vuelve a entrar por arriba */
            p->estrellas[i].x = GetRandomValue(0, ANCHO);
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Nave y disparos                                                   */
/* ------------------------------------------------------------------ */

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

static void disparar(Partida *p, const Sonidos *s)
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
                PlaySound(s->disparo);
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

/* ------------------------------------------------------------------ */
/*  Enemigos y bombas                                                 */
/* ------------------------------------------------------------------ */

/* Coloca la formación del nivel actual a partir de su dibujo en NIVELES */
static void crearOleada(Partida *p)
{
    p->totalEnemigos = 0;
    p->direccion = 1;

    for (int f = 0; f < FILAS_ENEMIGOS; f++)
    {
        for (int c = 0; c < COLUMNAS_ENEMIGOS; c++)
        {
            /* La fila f y la columna c ocupan la posición f * COLUMNAS + c
             * del array: así guardamos una cuadrícula en un array de una
             * sola dimensión. */
            Enemigo *e = &p->enemigos[f * COLUMNAS_ENEMIGOS + c];
            char celda = NIVELES[p->nivel][f][c];

            e->x = MARGEN_FILA + c * (ENEMIGO_ANCHO + HUECO_ENEMIGOS);
            e->y = MARGEN_SUPERIOR + f * (ENEMIGO_ALTO + HUECO_FILAS);
            e->activo = (celda != '.');
            e->tipo = e->activo ? celda - '0' : 0;   /* '2' - '0' = 2 */

            if (e->activo)
                p->totalEnemigos++;
        }
    }
}

static int contarEnemigos(const Partida *p)
{
    int vivos = 0;
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (p->enemigos[i].activo)
            vivos++;
    }
    return vivos;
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

/*
 * La formación se mueve de lado a lado como un bloque. Cuando cualquier
 * marciano toca un borde, todos cambian de sentido y bajan BAJADA píxeles.
 * Cuantos menos quedan, más deprisa van.
 */
static void moverEnemigos(Partida *p)
{
    int vivos = contarEnemigos(p);
    if (vivos == 0)
        return;

    float muertos = 1.0f - (float)vivos / p->totalEnemigos;   /* 0 al empezar, casi 1 al final */
    float vel = ENEMIGO_VEL + p->nivel * VEL_POR_NIVEL + VEL_EXTRA * muertos;
    bool tocaBorde = false;

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (!p->enemigos[i].activo)
            continue;

        p->enemigos[i].x += p->direccion * vel;

        if (p->enemigos[i].x < 0 || p->enemigos[i].x + ENEMIGO_ANCHO > ANCHO)
            tocaBorde = true;
    }

    if (tocaBorde)
    {
        p->direccion = -p->direccion;

        /* Deshacemos el último paso (para no quedarnos fuera) y bajamos */
        for (int i = 0; i < MAX_ENEMIGOS; i++)
        {
            if (!p->enemigos[i].activo)
                continue;
            p->enemigos[i].x += p->direccion * vel;
            p->enemigos[i].y += BAJADA;
        }
    }
}

static void soltarBombas(Partida *p)
{
    int probabilidad = PROB_BOMBA - p->nivel * PROB_POR_NIVEL;

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (!p->enemigos[i].activo)
            continue;

        if (GetRandomValue(1, probabilidad) != 1)
            continue;               /* este fotograma, este enemigo no dispara */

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

/* ------------------------------------------------------------------ */
/*  Colisiones                                                        */
/* ------------------------------------------------------------------ */

/* La nave estalla: pierde una vida y, si no le quedan, se acaba la partida */
static void destruirNave(Partida *p, const Sonidos *s)
{
    float centroX = p->naveX + NAVE_ANCHO / 2.0f;
    float centroY = p->naveY + NAVE_ALTO / 2.0f;

    crearExplosion(p, centroX, centroY, SKYBLUE, 50);
    crearExplosion(p, centroX, centroY, ORANGE, 30);
    crearExplosion(p, centroX, centroY, WHITE, 10);
    PlaySound(s->naveTocada);

    /* Quitamos las bombas que quedan para que no nos den nada más volver */
    for (int i = 0; i < MAX_BOMBAS; i++)
        p->bombas[i].activo = false;

    p->vidas--;
    p->invulnerable = INVULNERABLE;

    if (p->vidas <= 0)
    {
        p->vidas = 0;
        p->estado = GAME_OVER;
        PlaySound(s->gameOver);
    }
}

/* ¿Alguna bomba ha alcanzado la nave? */
static void comprobarImpactos(Partida *p, const Sonidos *s)
{
    if (p->invulnerable > 0)
        return;             /* recién tocada: las bombas la atraviesan */

    for (int i = 0; i < MAX_BOMBAS; i++)
    {
        if (!p->bombas[i].activo)
            continue;

        if (p->bombas[i].x >= p->naveX &&
            p->bombas[i].x <= p->naveX + NAVE_ANCHO &&
            p->bombas[i].y >= p->naveY &&
            p->bombas[i].y <= p->naveY + NAVE_ALTO)
        {
            destruirNave(p, s);
            return;         /* un solo impacto por fotograma */
        }
    }
}

/* ¿Algún disparo ha alcanzado a un marciano? */
static void comprobarColisiones(Partida *p, const Sonidos *s)
{
    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        if (!p->disparos[i].activo)
            continue;

        for (int j = 0; j < MAX_ENEMIGOS; j++)
        {
            Enemigo *e = &p->enemigos[j];
            if (!e->activo)
                continue;

            /* ¿Está el disparo dentro del rectángulo del enemigo? */
            if (p->disparos[i].x >= e->x &&
                p->disparos[i].x <= e->x + ENEMIGO_ANCHO &&
                p->disparos[i].y >= e->y &&
                p->disparos[i].y <= e->y + ENEMIGO_ALTO)
            {
                p->disparos[i].activo = false;
                e->activo = false;
                p->puntuacion += 10 * e->tipo;

                float centroX = e->x + ENEMIGO_ANCHO / 2.0f;
                float centroY = e->y + ENEMIGO_ALTO / 2.0f;
                crearExplosion(p, centroX, centroY, COLOR_TIPO[e->tipo], 25);
                crearExplosion(p, centroX, centroY, WHITE, 5);
                PlaySound(s->explosion);
                break;      /* el disparo ya no existe: pasamos al siguiente */
            }
        }
    }
}

/* Si un marciano llega a la altura de la nave, la invasión ha triunfado */
static void comprobarInvasion(Partida *p, const Sonidos *s)
{
    if (p->estado != JUGANDO)
        return;

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (p->enemigos[i].activo &&
            p->enemigos[i].y + ENEMIGO_ALTO >= p->naveY)
        {
            p->vidas = 1;           /* destruirNave quita la última */
            destruirNave(p, s);
            return;
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Partida                                                           */
/* ------------------------------------------------------------------ */

/* Prepara el nivel actual: nave al centro, sin disparos y oleada nueva */
static void empezarNivel(Partida *p)
{
    p->estado = JUGANDO;
    p->naveX = (ANCHO - NAVE_ANCHO) / 2;
    p->naveY = ALTO - NAVE_ALTO - 10;
    p->invulnerable = 0;

    for (int i = 0; i < MAX_DISPAROS; i++)
        p->disparos[i].activo = false;

    for (int i = 0; i < MAX_BOMBAS; i++)
        p->bombas[i].activo = false;

    crearOleada(p);
}

/* Empieza una partida desde cero: primer nivel, vidas llenas, 0 puntos */
static void nuevaPartida(Partida *p)
{
    p->nivel = 0;
    p->vidas = VIDAS_INICIALES;
    p->puntuacion = 0;
    p->fotograma = 0;

    for (int i = 0; i < MAX_PARTICULAS; i++)
        p->particulas[i].vida = 0;

    crearEstrellas(p);
    empezarNivel(p);
}

/* Toda la lógica de un fotograma mientras se juega */
static void actualizarJuego(Partida *p, const Sonidos *s)
{
    moverNave(p);
    disparar(p, s);
    soltarBombas(p);
    moverDisparos(p);
    moverBombas(p);
    moverEnemigos(p);
    comprobarColisiones(p, s);
    comprobarImpactos(p, s);
    comprobarInvasion(p, s);

    if (p->invulnerable > 0)
        p->invulnerable--;

    if (p->estado == JUGANDO && !quedanEnemigos(p))
    {
        for (int i = 0; i < MAX_BOMBAS; i++)
            p->bombas[i].activo = false;

        if (p->nivel == NUM_NIVELES - 1)
        {
            p->estado = VICTORIA;
            PlaySound(s->victoria);
        }
        else
        {
            p->estado = NIVEL_SUPERADO;
            PlaySound(s->nivelSuperado);
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Dibujo                                                            */
/* ------------------------------------------------------------------ */

static void dibujarMarciano(float x, float y, int fotograma, Color color)
{
    for (int f = 0; f < SPRITE_FILAS; f++)
    {
        for (int c = 0; c < SPRITE_COLS; c++)
        {
            if (SPRITE_MARCIANO[fotograma][f][c] == 'X')
                DrawRectangle((int)x + c * PIXEL, (int)y + f * PIXEL,
                              PIXEL, PIXEL, color);
        }
    }
}

static void dibujarNave(const Partida *p)
{
    DrawTriangle(
        (Vector2){ p->naveX + NAVE_ANCHO / 2.0f, p->naveY },             /* punta (arriba)       */
        (Vector2){ p->naveX,                     p->naveY + NAVE_ALTO }, /* abajo a la izquierda */
        (Vector2){ p->naveX + NAVE_ANCHO,        p->naveY + NAVE_ALTO }, /* abajo a la derecha   */
        SKYBLUE);
}

static void dibujarMensaje(const char *msg, Color color, const char *subtitulo)
{
    /* Banda semitransparente para que el texto se lea sobre el juego */
    DrawRectangle(0, ALTO / 2 - TAM_MENSAJE, ANCHO, TAM_MENSAJE * 2 + 40, Fade(BLACK, 0.6f));

    int anchoTexto = MeasureText(msg, TAM_MENSAJE);
    DrawText(msg, (ANCHO - anchoTexto) / 2, ALTO / 2 - TAM_MENSAJE / 2, TAM_MENSAJE, color);

    int anchoSub = MeasureText(subtitulo, TAM_SUBTITULO);
    DrawText(subtitulo, (ANCHO - anchoSub) / 2, ALTO / 2 + TAM_MENSAJE / 2 + 20,
             TAM_SUBTITULO, LIGHTGRAY);
}

static void dibujarJuego(const Partida *p)
{
    BeginDrawing();
    ClearBackground(BLACK);

    /* Estrellas: las rápidas (cercanas) más brillantes */
    for (int i = 0; i < MAX_ESTRELLAS; i++)
    {
        const Estrella *e = &p->estrellas[i];
        DrawPixel((int)e->x, (int)e->y, Fade(WHITE, e->vel / 1.5f));
    }

    /* La nave parpadea mientras es invulnerable, y no se ve si ha estallado */
    bool parpadeo = (p->invulnerable / 6) % 2 == 1;
    if (p->estado != GAME_OVER && !parpadeo)
        dibujarNave(p);

    for (int i = 0; i < MAX_DISPAROS; i++)
    {
        if (p->disparos[i].activo)
            DrawCircle(p->disparos[i].x, p->disparos[i].y, 3, RED);
    }

    for (int i = 0; i < MAX_BOMBAS; i++)
    {
        if (p->bombas[i].activo)
            DrawCircle(p->bombas[i].x, p->bombas[i].y, 3, YELLOW);
    }

    int fotogramaSprite = (p->fotograma / CAMBIO_SPRITE) % 2;
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        const Enemigo *e = &p->enemigos[i];
        if (e->activo)
            dibujarMarciano(e->x, e->y, fotogramaSprite, COLOR_TIPO[e->tipo]);
    }

    /* Partículas: se vuelven transparentes a medida que se les acaba la vida */
    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        const Particula *pt = &p->particulas[i];
        if (pt->vida > 0)
        {
            float alfa = (float)pt->vida / pt->vidaMax;
            DrawRectangle((int)pt->x, (int)pt->y, 3, 3, Fade(pt->color, alfa));
        }
    }

    DrawText(TextFormat("Nivel: %d/%d   Vidas: %d   Puntos: %d",
                        p->nivel + 1, NUM_NIVELES, p->vidas, p->puntuacion),
             10, 10, 20, WHITE);

    switch (p->estado)
    {
        case NIVEL_SUPERADO:
            dibujarMensaje(TextFormat("NIVEL %d SUPERADO", p->nivel + 1), YELLOW,
                           "Pulsa ENTER para continuar");
            break;
        case GAME_OVER:
            dibujarMensaje("GAME OVER", RED, "Pulsa ENTER para volver a jugar");
            break;
        case VICTORIA:
            dibujarMensaje("VICTORIA", GREEN, "Pulsa ENTER para volver a jugar");
            break;
        default:
            break;
    }

    EndDrawing();
}

/* ------------------------------------------------------------------ */
/*  Programa principal                                                */
/* ------------------------------------------------------------------ */

int main(void)
{
    InitWindow(ANCHO, ALTO, "Plaga Galáctica");
    InitAudioDevice();             /* Abre la tarjeta de sonido */
    SetTargetFPS(60);

    Sonidos sonidos = cargarSonidos();

    /* "static": la partida (con sus 500 partículas) se guarda fuera de la
     * pila, que tiene un tamaño limitado. */
    static Partida partida;
    nuevaPartida(&partida);

    while (!WindowShouldClose())
    {
        /* El fondo y las explosiones se animan siempre, también en los mensajes */
        partida.fotograma++;
        moverEstrellas(&partida);
        moverParticulas(&partida);

        if (partida.estado == JUGANDO)
        {
            actualizarJuego(&partida, &sonidos);
        }
        else if (IsKeyPressed(KEY_ENTER))
        {
            if (partida.estado == NIVEL_SUPERADO)
            {
                partida.nivel++;
                empezarNivel(&partida);
            }
            else
            {
                nuevaPartida(&partida);   /* GAME_OVER o VICTORIA */
            }
        }

        dibujarJuego(&partida);
    }

    descargarSonidos(&sonidos);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
