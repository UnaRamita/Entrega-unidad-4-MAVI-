#include "Player.h"

Player::Player(float x, float y, float scl, float spd) {
	TextureP = LoadTexture("Assets/Player.png");

	Pos = { x,y };
	Vel = { 0,0 };

	Jumping = false;
	InFloor = false;

	Speed = spd;
	JumpSpeed = 300.0;
	JumpTime = 0.5;
	JumpDuration = 0.5;
	Gravity = 200;
	Scale = scl;	
	Rotation = 0;
	HitBox = { (float)TextureP.width, (float)TextureP.height };
	Piso = GetScreenWidth()+40;
	BordeD = GetScreenHeight();
}
void Player::inputs() {
	//reseteo de veolicdad en cada iteracion
	Vel.x = 0;
	if (Jumping == false) {
		Vel.y = 0;
	}
	//toma de inputs
	//Derecha
	if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
		Vel.x += Speed;
	}
	//Izquierda
	if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
		Vel.x -= Speed;
	}
	//Salto
	if (IsKeyPressed(KEY_SPACE) && InFloor == true|| IsKeyPressed(KEY_SPACE) && JumpDuration>JumpTime) {
		JumpDuration += GetFrameTime();
		Jumping = true;
		Vel.y += JumpSpeed;
	}
}
void Player::move() {
	//deltatime para que la velocidad sea igual independientemente de los frames
	float dt = GetFrameTime();

	if (Pos.x > 0 && Pos.x < BordeD) {
		Pos.x += Vel.x*dt;
		Pos.x += Vel.y*dt;
	}
	//gravedad y salto
	if (Jumping == false && InFloor== false) {
		Pos.y += Gravity*dt;
	}
	if (JumpDuration >= JumpTime) {
		Jumping == false;
	}
	if (Jumping==true) {
		Pos.y -= JumpSpeed * dt;
	}
	if (Pos.y + HitBox.y >= Piso) {
		InFloor = true;
		//por si se traspasa el piso
		Pos.y = Piso;
	}
}
void Player::draw() {
	//Dibujo de textura
	DrawTextureEx(TextureP, Pos, Rotation, Scale, WHITE);
}
void Player::Update() {
	inputs();
	move();
	draw();
}
