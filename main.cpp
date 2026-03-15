#include<iostream>
#include<stdlib.h>
#include "Pion.h"
#include "Culoare.h"
#include "Tabla.h"
#include "Game.h"

#include "raylib.h"


int main() {
	
	Game* game = new Game(800, 820);
	delete game;

	std::cin.get();
}