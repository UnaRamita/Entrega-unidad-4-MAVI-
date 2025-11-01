#include "Window.h"
#include "Player.h"

using namespace std;
//tamaño de ventana
int screenWidth = 1280;
int screenHeight = 720;

int main(void)
{

    //creacion de ventana
    InitWindow(screenWidth, screenHeight, " ");
    //clases
    Window window;
    Player player(500,250,0.5,100);
   
    SetTargetFPS(60);

    // Bucle principal del juego (se repite hasta que se cierre la ventana)
    while (!WindowShouldClose())
    {
        // Iniciamos la etapa de dibujo
        BeginDrawing();

        window.Load();
        player.Update();

        // Finalizamos el dibujo
        EndDrawing();
    }

    CloseWindow();

    return 0;
}

