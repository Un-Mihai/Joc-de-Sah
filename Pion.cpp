#include "Pion.h"
#include "Tabla.h"

Pion::Pion(int x, int y, Culoare culoare) : Piesa(x, y, culoare){}

void Pion::afisare(std::ostream& os) const{
	os << 'P';
}

void Pion::calcMutariValide(const Tabla& tabla) {
	numar_mutari_valide = 0;
	if (this->culoare == Culoare::ALB) {
		if (y == 6 && tabla.getInfoPiesa(y - 2, x) == 0) {
			mutari_valide[numar_mutari_valide++] = (y - 2) * 10 + x;
		}
		if (y > 0) {
			if (x > 0 && tabla.getInfoPiesa(y - 1, x - 1) == 2) {
				mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + (x - 1);
			}
			if (tabla.getInfoPiesa(y - 1, x) == 0) {
				mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + x;
			}
			if (x > 0 && tabla.getInfoPiesa(y - 1, x - 1) == 2) {
				mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + (x - 1);
			}
			if (x < 7 && tabla.getInfoPiesa(y - 1, x + 1) == 2) {
				mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + (x + 1);
			}
		}
	}else if (this->culoare == Culoare::NEGRU) {
		if (y < 7) {
			if (x > 0 && tabla.getInfoPiesa(y + 1, x - 1) == 1) {
				mutari_valide[numar_mutari_valide++] = (y + 1) * 10 + (x - 1);
			}
			if (tabla.getInfoPiesa(y + 1, x) == 0) {
				mutari_valide[numar_mutari_valide++] = (y + 1) * 10 + x;
			}
			if (x < 7 && tabla.getInfoPiesa(y + 1, x + 1) == 1) {
				mutari_valide[numar_mutari_valide++] = (y + 1) * 10 + (x + 1);
			}
		}
		if (y == 1 && tabla.getInfoPiesa(y + 2, x) == 0) {
			mutari_valide[numar_mutari_valide++] = (y + 2) * 10 + x;
		}
	}
}