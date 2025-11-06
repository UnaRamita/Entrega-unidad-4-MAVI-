#include "Player.h"

Player::Player(float x, float scl, float spd) {
	TextureP = LoadTexture("Assets/Player.png");
	JumpS = LoadSound("Assets/Jump.wav");

	Pos = { x,(float)GetScreenHeight() - 100- (float)TextureP.height * scl };
	InitPos = Pos;
	Vel = { 0,0 };

	Jumping = false;
	InFloor = false;

	Speed = spd;
	JumpSpeed = 150.0;
	JumpTime = 0.5;
	JumpDuration = 0;
	Gravity = 200;
	Scale = scl;	
	Rotation = 0;
	HitBox = { (float)TextureP.width*scl, (float)TextureP.height*scl };
	Piso = GetScreenHeight()-100;
	BordeD = GetScreenWidth();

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
	if (IsKeyPressed(KEY_SPACE) && InFloor == true) {
		Jumping = true;
		Vel.y += JumpSpeed;
		PlaySound(JumpS);
	}
	if (IsKeyDown(KEY_R)) {
		Pos = InitPos;
	}
}
void Player::move() {
	//deltatime para que la velocidad sea igual independientemente de los frames
	float dt = GetFrameTime();

	if (Pos.x > 0 && Pos.x+HitBox.x < BordeD) {
		Pos.x += Vel.x*dt;
	}
	else if (Pos.x <= 0 && Vel.x > 0) {
		Pos.x += Vel.x * dt;
	}
	else if (Pos.x + HitBox.x >= BordeD && Vel.x < 0) {
		Pos.x += Vel.x * dt;
	}
	//por si pasa los bordes
	if (Pos.x < 0) {
		Pos.x = 0;
	}
	if (Pos.x + HitBox.x > BordeD) {
		Pos.x = BordeD - HitBox.x;
	}
	//gravedad y salto
	if (Jumping == false && InFloor== false) {
		Pos.y += Gravity*dt;
	}
	if (JumpDuration >= JumpTime) {
		Jumping = false;
		JumpDuration = 0;
	}
	if (Jumping==true) {
		Pos.y -= JumpSpeed * dt;
		JumpDuration += GetFrameTime();
	}
	if (Pos.y >= Piso-HitBox.y) {
		InFloor = true;
		//por si se traspasa el piso
		Pos.y = Piso-HitBox.y;
	}
	else if (Pos.y < Piso - HitBox.y) { InFloor = false; }
}
void Player::draw() {
	//Dibujo de textura
	DrawTextureEx(TextureP, Pos, Rotation, Scale, WHITE);
	//comentar o eliminar estos para la entrega estos para la entrega
	//hitbox
	//DrawRectangleLines(Pos.x, Pos.y, HitBox.x, HitBox.y, RED);
	//piso
	//DrawLine(20, Piso, BordeD, Piso, RED);
    //texto
	//if (Jumping) {
	//	DrawText("Jump: TRUE", 20, 20, 10, WHITE);
	//}
}
void Player::Update() {
	inputs();
	move();
	draw();
	hud.Update(Pos);
}
