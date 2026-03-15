#include "Cal.h"
#include "Tabla.h"

Cal::Cal(int x, int y, Culoare culoare) : Piesa(x, y, culoare) {}

void Cal::afisare(std::ostream& os) const {
	os << 'C';
}

void Cal::calcMutariValide(const Tabla& tabla) {
	numar_mutari_valide = 0;
	int info = (culoare == Culoare::ALB) ? 1 : 2;
	if (y > 1) {
		if (x > 0) {
			if (tabla.getInfoPiesa(y - 2, x - 1) != info) {
				mutari_valide[numar_mutari_valide++] = (y - 2) * 10 + (x - 1);
			}
		}
		if (x < 7) {
			if (tabla.getInfoPiesa(y - 2, x + 1) != info) {
				mutari_valide[numar_mutari_valide++] = (y - 2) * 10 + (x + 1);
			}
		}
	}
	if (y > 0) {
		if (x > 1) {
			if (tabla.getInfoPiesa(y - 1, x - 2) != info) {
				mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + (x - 2);
			}
		}
		if (x < 6) {
			if (tabla.getInfoPiesa(y - 1, x + 2) != info) {
				mutari_valide[numar_mutari_valide++] = (y - 1) * 10 + (x + 2);
			}
		}
	}
	if (y < 7) {
		if (x > 0) {
			if (tabla.getInfoPiesa(y + 1, x - 1) != info) {
				mutari_valide[numar_mutari_valide++] = (y + 1) * 10 + (x - 2);
			};
		}
		if (x < 6) {
			if (tabla.getInfoPiesa(y + 1, x - 1) != info) {
				mutari_valide[numar_mutari_valide++] = (y + 1) * 10 + (x + 2);
			};
		}
	}
	if (y < 6) {
		if (x > 0) {
			if (tabla.getInfoPiesa(y + 2, x - 1) != info) {
				mutari_valide[numar_mutari_valide++] = (y + 2) * 10 + (x - 1);
			};
		}
		if (x < 7) {
			if (tabla.getInfoPiesa(y + 2, x + 1) != info) {
				mutari_valide[numar_mutari_valide++] = (y + 2) * 10 + (x + 1);
			};
		}
	}
}
