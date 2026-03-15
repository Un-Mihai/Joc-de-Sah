#include "Rege.h"
#include "Tabla.h"

Rege::Rege(int x, int y, Culoare culoare) : Piesa(x, y, culoare) {}

void Rege::afisare(std::ostream& os) const {
	os << 'K';
}

void Rege::calcMutariValide(const Tabla& tabla) {
	numar_mutari_valide = 0;
	int info = (culoare == Culoare::ALB) ? 1 : 2;
	if (y > 0) {
		if (x > 0 && tabla.getInfoPiesa(y - 1, x - 1) != info) {
			mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + (x - 1);
		}
		if (tabla.getInfoPiesa(y - 1, x) != info) {
			mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + x;
		}
		if (x < 7 && tabla.getInfoPiesa(y - 1, x + 1) != info) {
			mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + (x + 1);
		}
	}
	if (x > 0 && tabla.getInfoPiesa(y, x - 1) != info) {
		mutari_valide[numar_mutari_valide++] = y * 10 + (x - 1);
	}
	if (x < 7 && tabla.getInfoPiesa(y, x + 1) != info) {
		mutari_valide[numar_mutari_valide++] = y * 10 + (x + 1);
	}
	if (y < 7) {
		if (x > 0 && tabla.getInfoPiesa(y + 1, x - 1) != info) {
			mutari_valide[numar_mutari_valide++] =  (y + 1) * 10 + (x - 1);
		}
		if (tabla.getInfoPiesa(y + 1, x) != info) {
			mutari_valide[numar_mutari_valide++] = (y + 1) * 10 + x;
		}
		if (x < 7 && tabla.getInfoPiesa(y + 1, x + 1) != info) {
			mutari_valide[numar_mutari_valide++] = (y + 1) * 10 + (x + 1);
		}
	}
}
