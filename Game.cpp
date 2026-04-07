#include "Game.h"
//#include "raylib.h"

Game::Game(int width, int height) {
	this->width = width;
	this->height = height;
	tabla = new Tabla();

	patrat_selectat = -1;
	patrat_atacat = -1;

	InitWindow(width, height, "Sah legendar");
	SetTargetFPS(60);

	incarcaTexturi();

	pornesteJocul();
}

void Game::incarcaTexturi() {
	Image img_tura_alb = LoadImage("Assets/Tura_Alb.png");
	textura_tura_alb = LoadTextureFromImage(img_tura_alb);
	UnloadImage(img_tura_alb);

	Image img_cal_alb = LoadImage("Assets/Cal_Alb.png");
	textura_cal_alb = LoadTextureFromImage(img_cal_alb);
	UnloadImage(img_cal_alb);

	Image img_nebun_alb = LoadImage("Assets/Nebun_Alb.png");
	textura_nebun_alb = LoadTextureFromImage(img_nebun_alb);
	UnloadImage(img_nebun_alb);

	Image img_rege_alb = LoadImage("Assets/Rege_Alb.png");
	textura_rege_alb = LoadTextureFromImage(img_rege_alb);
	UnloadImage(img_rege_alb);

	Image img_regina_alb = LoadImage("Assets/Regina_Alb.png");
	textura_regina_alb = LoadTextureFromImage(img_regina_alb);
	UnloadImage(img_regina_alb);

	Image img_pion_alb = LoadImage("Assets/Pion_Alb.png");
	textura_pion_alb = LoadTextureFromImage(img_pion_alb);
	UnloadImage(img_pion_alb);

	Image img_tura_negru = LoadImage("Assets/Tura_Negru.png");
	textura_tura_negru = LoadTextureFromImage(img_tura_negru);
	UnloadImage(img_tura_negru);

	Image img_cal_negru = LoadImage("Assets/Cal_Negru.png");
	textura_cal_negru = LoadTextureFromImage(img_cal_negru);
	UnloadImage(img_cal_negru);

	Image img_nebun_negru = LoadImage("Assets/Nebun_Negru.png");
	textura_nebun_negru = LoadTextureFromImage(img_nebun_negru);
	UnloadImage(img_nebun_negru);

	Image img_rege_negru = LoadImage("Assets/Rege_Negru.png");
	textura_rege_negru = LoadTextureFromImage(img_rege_negru);
	UnloadImage(img_rege_negru);

	Image img_regina_negru = LoadImage("Assets/Regina_Negru.png");
	textura_regina_negru = LoadTextureFromImage(img_regina_negru);
	UnloadImage(img_regina_negru);

	Image img_pion_negru = LoadImage("Assets/Pion_Negru.png");
	textura_pion_negru = LoadTextureFromImage(img_pion_negru);
	UnloadImage(img_pion_negru);

}

void Game::deseneazaTabla() {
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			if (i * 10 + j == patrat_selectat) {
				DrawRectangle(j * 100, i * 100 + 20, 100, 100, (Color){213, 165, 154, 255});
			}
			else {
				DrawRectangle(j * 100, i * 100 + 20, 100, 100, (((i + j) % 2) ? BLACK : WHITE));
			}
		}
	}
}

void Game::deseneazaPiesele() {
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			int info = tabla->getTipPiesa(i, j);
			if (info == 0) {
				continue;
			}
			switch (info) {
				case 11:
					DrawTexture(textura_pion_alb, j * 100, i * 100 + 20, WHITE);
					break;
				case 12:
					DrawTexture(textura_tura_alb, j * 100, i * 100 + 20, WHITE);
					break;
				case 13:
					DrawTexture(textura_cal_alb, j * 100, i * 100 + 20, WHITE);
					break;
				case 14:
					DrawTexture(textura_nebun_alb, j * 100, i * 100 + 20, WHITE);
					break;
				case 15:
					DrawTexture(textura_rege_alb, j * 100, i * 100 + 20, WHITE);
					break;
				case 16:
					DrawTexture(textura_regina_alb, j * 100, i * 100 + 20, WHITE);
					break;
				case 21:
					DrawTexture(textura_pion_negru, j * 100, i * 100 + 20, WHITE);
					break;
				case 22:
					DrawTexture(textura_tura_negru, j * 100, i * 100 + 20, WHITE);
					break;
				case 23:
					DrawTexture(textura_cal_negru, j * 100, i * 100 + 20, WHITE);
					break;
				case 24:
					DrawTexture(textura_nebun_negru, j * 100, i * 100 + 20, WHITE);
					break;
				case 25:
					DrawTexture(textura_rege_negru, j * 100, i * 100 + 20, WHITE);
					break;
				case 26:
					DrawTexture(textura_regina_negru, j * 100, i * 100 + 20, WHITE);
					break;
			}
		}
	}
}

void Game::verificaPatratSelectat() {
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		int x = GetMouseX();
		int y = GetMouseY();
		if (y < 20 || (y / 100) * 10 + x / 100 == patrat_selectat) {
			patrat_selectat = -1;
		}
		else if (patrat_selectat != -1) {
			patrat_atacat = (y / 100) * 10 + x / 100;
			tabla->verificaMutare(patrat_selectat % 10, patrat_selectat / 10, x / 100, y / 100);
			patrat_selectat = -1;
			patrat_atacat = -1;
		}
		else{
			patrat_selectat = (y / 100) * 10 + x / 100;
		}
	}
}

void Game::pornesteJocul() {
	
	
	while (!WindowShouldClose()) {
		if (!tabla->isJocFinalizat()) {
			ClearBackground(BLACK);
			verificaPatratSelectat();
			BeginDrawing();
			DrawFPS(0, 0);
			deseneazaTabla();
			deseneazaPiesele();
			EndDrawing();
		}
	}


}

Game::~Game() {
	CloseWindow();
}