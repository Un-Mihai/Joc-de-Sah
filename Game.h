#ifndef CLASS_GAME_H
#define CLASS_GAME_H

#include "Tabla.h"
#include "raylib.h"

class Game {
private:
	int width;
	int height;
	Tabla* tabla;

	int patrat_selectat;
	int patrat_atacat;

	Texture2D textura_pion_alb;
	Texture2D textura_tura_alb;
	Texture2D textura_cal_alb;
	Texture2D textura_nebun_alb;
	Texture2D textura_rege_alb;
	Texture2D textura_regina_alb;

	Texture2D textura_pion_negru;
	Texture2D textura_tura_negru;
	Texture2D textura_cal_negru;
	Texture2D textura_nebun_negru;
	Texture2D textura_rege_negru;
	Texture2D textura_regina_negru;

public:
	Game(int, int);
	~Game();

private:
	void pornesteJocul();
	void incarcaTexturi();
	void deseneazaTabla();
	void deseneazaPiesele();
	void verificaPatratSelectat();
};

#endif