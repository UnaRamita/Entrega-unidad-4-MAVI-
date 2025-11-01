#include <iostream>
#include "raylib.h"

using namespace std;
class Player {
private:
	Texture2D TextureP;

	Vector2 Pos;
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


	void inputs();
	void move();
	void draw();
public:
	Player(float x, float y, float scl, float spd);

	Vector2 getpos()const { return Pos; } //esto para poner la posicion en pantalla

	void Update();

};
