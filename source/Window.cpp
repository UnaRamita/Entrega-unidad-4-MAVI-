#include "Window.h"

Window::Window() {
	BackgroundTexture = LoadTexture("Assets/Background.png");
}
void Window::Load() {
	//tamaño de la ventana
	int screenX = GetScreenWidth();
	int screenY = GetScreenHeight();
	//fondo
	DrawTextureEx(BackgroundTexture, { 0,0 }, 0.0f, 0.89f, WHITE);
}
