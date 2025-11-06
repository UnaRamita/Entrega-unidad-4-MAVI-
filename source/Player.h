#include <iostream>
#include "Hud.h"
#include "raylib.h"

using namespace std;
class Player {
private:
	Texture2D TextureP;

	Sound JumpS;

	Vector2 Pos;
	Vector2 InitPos;
	Vector2 Vel;
	Vector2 HitBox;

	bool InFloor;
	bool Jumping;

	float Speed;
	float JumpSpeed;
	float JumpTime;
	float JumpDuration;
	float Gravity;
	float Scale;
	float Rotation;
	float Piso;
	float BordeD;

	Hud hud;

	void inputs();
	void move();
	void draw();
public:
	Player(float x, float scl, float spd);

	Vector2 getpos()const { return Pos; } //esto para poner la posicion en pantalla

	void Update();

};
