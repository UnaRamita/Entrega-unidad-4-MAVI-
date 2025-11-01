#include <iostream>
#include "raylib.h"

using namespace std;

class Window {
private:
	Texture2D BackgroundTexture;
public:
	Window();
	void Load();
};