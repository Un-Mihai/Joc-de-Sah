#include "Regina.h"
#include "Tabla.h"
#include<algorithm>

Regina::Regina(int x, int y, Culoare culoare) : Piesa(x, y, culoare) {}

void Regina::afisare(std::ostream& os) const {
	os << 'Q';
}

void Regina::parcurgeLinie(int temp_x, int temp_y, int pas_x, int pas_y, const Tabla& tabla) {
	while (temp_x >= 0 && temp_x <= 7 && temp_y >= 0 && temp_y <= 7) {
		int info = tabla.getInfoPiesa(temp_y, temp_x);
		if (info == 0) {
			mutari_valide[numar_mutari_valide++] = temp_y * 10 + temp_x;
			temp_x += pas_x;
			temp_y += pas_y;
			continue;
		}
		if (info == 1 && this->culoare == Culoare::NEGRU) {
			mutari_valide[numar_mutari_valide++] = temp_y * 10 + temp_x;
		}
		if (info == 2 && this->culoare == Culoare::ALB) {
			mutari_valide[numar_mutari_valide++] = temp_y * 10 + temp_x;
		}
		break;
	}
}

void Regina::calcMutariValide(const Tabla& tabla) {
	numar_mutari_valide = 0;

	parcurgeLinie(x + 1, y, 1, 0, tabla);
	parcurgeLinie(x - 1, y, -1, 0, tabla);
	parcurgeLinie(x, y + 1, 0, 1, tabla);
	parcurgeLinie(x, y - 1, 0, -1, tabla);
	
	parcurgeLinie(x - 1, y - 1, -1, -1, tabla);
	parcurgeLinie(x - 1, y + 1, -1, 1, tabla);
	parcurgeLinie(x + 1, y - 1, 1, -1, tabla);
	parcurgeLinie(x + 1, y + 1, 1, 1, tabla);

	if (numar_mutari_valide > 0) {
		std::sort(mutari_valide, mutari_valide + numar_mutari_valide);
	}
}
