#include "Piesa.h"
#include<iostream>

Piesa::Piesa(int x, int y, Culoare culoare) {
	this->x = x;
	this->y = y;
	this->culoare = culoare;
	this->numar_mutari_valide = 0;
}

std::ostream& operator << (std::ostream& os, const Piesa& piesa) {
	if ((piesa.x + piesa.y) % 2) {
		os << "\033[48;5;237m";
	}
	else {
		os << "\033[48;5;245m";
	}
	os << ' ' << ((piesa.culoare == Culoare::ALB) ? "\033[1;38;5;255m" : "\033[1;38;5;232m");
	piesa.afisare(os);
	return os;
}

Culoare Piesa::getCuloare() {
	return this->culoare;
}

bool Piesa::verificareMutare(int x, int y, const Tabla& tabla) {
	this->calcMutariValide(tabla);
	int mutare = y * 10 + x;
	int left = 0;
	int right = numar_mutari_valide;
	int mij = (left + right) / 2;
	while (mutari_valide[mij] != mutare && left < right) {
		if (mutare < mutari_valide[mij]) {
			right = mij - 1;
		}
		else {
			left = mij + 1;
		}
		mij = (left + right) / 2;
	}
	if (mutari_valide[mij] == mutare) {
		return true;
	}
	return false;
}

int Piesa::getX() {
	return this->x;
}

int Piesa::getY() {
	return this->y;
}

void Piesa::setCoord(int x, int y) {
	this->x = x;
	this->y = y;
}

int Piesa::getNumarMutariValide(const Tabla& tabla) {
	this->calcMutariValide(tabla);
	return numar_mutari_valide;
}

int Piesa::getMutare(int numar_mutare) {
	return mutari_valide[numar_mutare];
}