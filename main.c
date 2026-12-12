#include <raylib.h>

/* Ventana */
#define ANCHO 800
#define ALTO  600

int main(void)
{
    InitWindow(ANCHO, ALTO, "Plaga galactica");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Hola mundo", 10, 10, 20, WHITE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}