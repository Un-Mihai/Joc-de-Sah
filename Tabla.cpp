#include "Tabla.h"
#include "Pion.h"
#include "SpatiuLiber.h"
#include "Tura.h"
#include "Cal.h"
#include "Nebun.h"
#include "Rege.h"
#include "Regina.h"

Tabla::Tabla() {

	//resetareConsola();

	piese[0][0] = new Tura(0, 0, Culoare::NEGRU);
	piese[0][7] = new Tura(7, 0, Culoare::NEGRU);

	piese[0][1] = new Cal(1, 0, Culoare::NEGRU);
	piese[0][6] = new Cal(6, 0, Culoare::NEGRU);

	piese[0][2] = new Nebun(2, 0, Culoare::NEGRU);
	piese[0][5] = new Nebun(5, 0, Culoare::NEGRU);

	piese[0][3] = new Regina(3, 0, Culoare::NEGRU);

	piese[0][4] = new Rege(4, 0, Culoare::NEGRU);
	coordonate_rege_negru = 0 * 10 + 4;

	for (int i = 0; i < 8; i++) {
		piese[1][i] = new Pion(i, 1, Culoare::NEGRU);
	}


	for (int i = 2; i < 6; i++) {
		for (int j = 0; j < 8; j++) {
			piese[i][j] = new SpatiuLiber(j, i, (((i + j) % 2) ? Culoare::NEGRU : Culoare::ALB));
		}
	}


	piese[7][0] = new Tura(0, 7, Culoare::ALB);
	piese[7][7] = new Tura(7, 7, Culoare::ALB);

	piese[7][1] = new Cal(1, 7, Culoare::ALB);
	piese[7][6] = new Cal(6, 7, Culoare::ALB);

	piese[7][2] = new Nebun(2, 7, Culoare::ALB);
	piese[7][5] = new Nebun(5, 7, Culoare::ALB);

	piese[7][3] = new Regina(3, 7, Culoare::ALB);

	piese[7][4] = new Rege(4, 7, Culoare::ALB);
	coordonate_rege_alb = 7 * 10 + 4;

	for (int i = 0; i < 8; i++) {
		piese[6][i] = new Pion(i, 6, Culoare::ALB);
	}


	joc_finalizat = false;
	albul_la_rand = true;

	rocada_mare_alb = true;
	rocada_mare_negru = true;
	rocada_mica_alb = true;
	rocada_mica_negru = true;

	//afisareTabla();
	//citesteMutari();
	
}

void Tabla::afisareTabla() {
	std::cout << "  ";
	for (int i = 0; i < 8; i++) {
		std::cout << ' ' << (char)('a' + i) << ' ';
	}
	std::cout << '\n';

	for (int i = 0; i < 8; i++) {
		std::cout << "\033[48;5;238m\033[38;5;255m" << 8 - i << ' ';
		for (int j = 0; j < 8; j++) {
			std::cout << *piese[i][j] << ' ';
		}
		std::cout << "\033[48;5;238m\033[38;5;255m" << ' ' << 8 - i;
		std::cout << "\n";
	}

	std::cout << "  ";
	for (int i = 0; i < 8; i++) {
		std::cout << ' ' << (char)('a' + i) << ' ';
	}
	std::cout << '\n';
	
	std::cout << "\033[48;5;247m";
	std::cout << '\n';
}

void Tabla::resetareConsola() {
	std::cout << "\033[48;5;238m\033[2J\033[H";
}

void Tabla::citesteMutari() {
	while (!joc_finalizat) {
		if (albul_la_rand) {
			std::cout << "Mutare pentru Alb: ";
		}
		else {
			std::cout << "Mutare pentru Negru: ";
		}

		char mutare[10];
		std::cin.getline(mutare, sizeof(mutare));

		int x_piesa, y_piesa, x_dest, y_dest;
		x_piesa = mutare[0] - 'a';
		y_piesa = 8 - (mutare[1] - '0');
		x_dest = mutare[2] - 'a';
		y_dest = 8 - (mutare[3] - '0');

		if (x_piesa < 0 || x_piesa > 7 || y_piesa < 0 || y_piesa > 7 || x_dest < 0 || x_dest > 7 || y_dest < 0 || y_dest > 7) {
			afisareEroare("Pozitii invalide");
			continue;
		}

		verificaMutare(x_piesa, y_piesa, x_dest, y_dest);
	}
}

void Tabla::verificaMutare(int x_piesa, int y_piesa, int x_dest, int y_dest) {
	Piesa* piesa_selectata = piese[y_piesa][x_piesa];
	Piesa* piesa_atacata = piese[y_dest][x_dest];

	if (dynamic_cast<SpatiuLiber*>(piesa_selectata) != nullptr) {
		afisareEroare("Nu poti muta spatii!");
		return;
	}

	if (albul_la_rand && piesa_selectata->getCuloare() != Culoare::ALB) {
		afisareEroare("Trebuie sa selectezi piesele tale!");
		return;
	}

	if (!albul_la_rand && piesa_selectata->getCuloare() != Culoare::NEGRU) {
		afisareEroare("Trebuie sa selectezi piesele tale!");
		return;
	}

	if (piesa_selectata->getCuloare() == piesa_atacata->getCuloare() && dynamic_cast<SpatiuLiber*>(piesa_atacata) == nullptr) {
		afisareEroare("Nu poti ataca piesele tale!");
		return;
	}

	if (dynamic_cast<Rege*>(piesa_selectata) != nullptr) {
		if (isRocadaPosibila(x_dest, y_dest, piesa_selectata->getCuloare())) {
			realizeazaRocada(piesa_selectata, x_dest, y_dest);
			return;
		}
	}

	if (!piesa_selectata->verificareMutare(x_dest, y_dest, *this)) {
		afisareEroare("Mutarea este imposibila pentru piesa selectata!");
		return;
	}

	if (isMutareInSah(piesa_selectata, piesa_atacata)) {
		afisareEroare("Nu iti poti baga regele in sah!");
		return;
	}
	
	mutaPiesa(piesa_selectata, piesa_atacata);

}

void Tabla::mutaPiesa(Piesa* piesa_selectata, Piesa* piesa_atacata) {
	int x_dest = piesa_atacata->getX();
	int y_dest = piesa_atacata->getY();

	if (piesa_selectata->getCuloare() == Culoare::ALB && (rocada_mare_alb || rocada_mica_alb)) {
		if (dynamic_cast<Tura*>(piesa_selectata) != nullptr) {
			if (piesa_selectata->getX() == 0 && piesa_selectata->getY() == 7) {
				rocada_mare_alb = false;
			}else if (piesa_selectata->getX() == 7 && piesa_selectata->getY() == 7) {
				rocada_mica_alb = false;
			}
		}
	}

	if (piesa_selectata->getCuloare() == Culoare::NEGRU && (rocada_mare_negru || rocada_mica_negru)) {
		if (dynamic_cast<Tura*>(piesa_selectata) != nullptr) {
			if (piesa_selectata->getX() == 0 && piesa_selectata->getY() == 0) {
				rocada_mare_negru = false;
			}
			else if (piesa_selectata->getX() == 7 && piesa_selectata->getY() == 0) {
				rocada_mica_negru = false;
			}
		}
	}


	delete piesa_atacata;

	piese[y_dest][x_dest] = piesa_selectata;
	piese[piesa_selectata->getY()][piesa_selectata->getX()] = new SpatiuLiber(piesa_selectata->getX(), piesa_selectata->getY(), piesa_selectata->getCuloare());

	piesa_selectata->setCoord(x_dest, y_dest);
	if (dynamic_cast<Rege*>(piesa_selectata) != nullptr) {
		if (piesa_selectata->getCuloare() == Culoare::ALB) {
			coordonate_rege_alb = y_dest * 10 + x_dest;
			rocada_mare_alb = false;
			rocada_mica_alb = false;
		}
		else {
			coordonate_rege_negru = y_dest * 10 + x_dest;
			rocada_mare_negru = false;
			rocada_mica_negru = false;
		}
	}

	int coordonate_rege_inamic = (albul_la_rand) ? coordonate_rege_negru : coordonate_rege_alb;
	Culoare culoare_rege_inamic = (albul_la_rand) ? Culoare::NEGRU : Culoare::ALB;
	int x_rege_inamic = coordonate_rege_inamic % 10;
	int y_rege_inamic = coordonate_rege_inamic / 10;
	
	if (isCasutaInSah(x_rege_inamic, y_rege_inamic, culoare_rege_inamic)) {
		if (!existaMutariPosibile(culoare_rege_inamic)) {
			afisareEroare("SAH MAT!");
			joc_finalizat = true;
			return;
		}
	}

	//resetareConsola();
	//afisareTabla();
	albul_la_rand = !albul_la_rand;
}

int Tabla::getInfoPiesa(int y, int x) const{
	if (y < 0 || y > 7 || x < 0 || x > 7) {
		return -1;
	}

	if (dynamic_cast<SpatiuLiber*>(piese[y][x]) != nullptr) {
		return 0;
	}
	if (piese[y][x]->getCuloare() == Culoare::ALB) {
		return 1;
	}
	return 2;
}

bool Tabla::isMutareInSah(Piesa* piesa_selectata, Piesa* piesa_atacata) {
	bool mutare_in_sah = false;
	piese[piesa_atacata->getY()][piesa_atacata->getX()] = piesa_selectata;
	piese[piesa_selectata->getY()][piesa_selectata->getX()] = new SpatiuLiber(piesa_selectata->getX(), piesa_selectata->getY(), piesa_selectata->getCuloare());

	int temp_coordonate_rege = (piesa_selectata->getCuloare() == Culoare::ALB) ? coordonate_rege_alb : coordonate_rege_negru;
	if (dynamic_cast<Rege*>(piesa_selectata) != nullptr) {
		if (piesa_selectata->getCuloare() == Culoare::ALB) {
			coordonate_rege_alb = piesa_atacata->getY() * 10 + piesa_atacata->getX();
		}
		else {
			coordonate_rege_negru = piesa_atacata->getY() * 10 + piesa_atacata->getX();
		}
	}

	if(isRegeInSah(piesa_selectata->getCuloare())) {
		delete piese[piesa_selectata->getY()][piesa_selectata->getX()];
		mutare_in_sah = true;
	}
	
	piese[piesa_selectata->getY()][piesa_selectata->getX()] = piesa_selectata;
	piese[piesa_atacata->getY()][piesa_atacata->getX()] = piesa_atacata;
	if (piesa_selectata->getCuloare() == Culoare::ALB) {
		coordonate_rege_alb = temp_coordonate_rege;
	}
	else {
		coordonate_rege_negru = temp_coordonate_rege;
	}
	return mutare_in_sah;
}

bool Tabla::isLinieInSah(int temp_x, int temp_y, int pas_x, int pas_y, Culoare culoare) {
	while (temp_x >= 0 && temp_x <=7 && temp_y >= 0 && temp_y <= 7) {
		if (dynamic_cast<SpatiuLiber*>(piese[temp_y][temp_x]) != nullptr) {
			temp_x += pas_x;
			temp_y += pas_y;
			continue;
		}
		if (piese[temp_y][temp_x]->getCuloare() == culoare) {
			break;
		}
		if (dynamic_cast<Regina*>(piese[temp_y][temp_x]) != nullptr){
			return true;
		}
		if ((pas_x == 0 || pas_y == 0) && dynamic_cast<Tura*>(piese[temp_y][temp_x]) != nullptr) {
			return true;
		}
		if ((pas_x != 0 && pas_y != 0) && dynamic_cast<Nebun*>(piese[temp_y][temp_x]) != nullptr) {
			return true;
		}
		return false;
	}
	return false;
}

bool Tabla::isCasutaInSahDePion(int x, int y, Culoare culoare) {
	int pas_y = (culoare == Culoare::ALB) ? -1 : 1;
	int info_inamic = (culoare == Culoare::ALB) ? 2 : 1;
	int info_diag_stanga = getInfoPiesa(y + pas_y, x - 1);
	int info_diag_dreapta = getInfoPiesa(y + pas_y, x + 1);

	if (info_diag_stanga == info_inamic && dynamic_cast<Pion*>(piese[y + pas_y][x - 1]) != nullptr || dynamic_cast<Rege*>(piese[y + pas_y][x - 1]) != nullptr) {
		return true;
	}
	if (info_diag_dreapta == info_inamic && dynamic_cast<Pion*>(piese[y + pas_y][x + 1]) != nullptr || dynamic_cast<Rege*>(piese[y + pas_y][x + 1]) != nullptr) {
		return true;
	}

	return false;
}

bool Tabla::isCasutaInSahDeCal(int x, int y, Culoare culoare) {
	int info_inamic = (culoare == Culoare::ALB) ? 2 : 1;
	if (info_inamic == getInfoPiesa(y - 2, x + 1) && dynamic_cast<Cal*>(piese[y - 2][x + 1]) != nullptr) {
		return true;
	}
	if (info_inamic == getInfoPiesa(y - 2, x - 1) && dynamic_cast<Cal*>(piese[y - 2][x - 1]) != nullptr) {
		return true;
	}
	if (info_inamic == getInfoPiesa(y + 1, x + 2) && dynamic_cast<Cal*>(piese[y + 1][x + 2]) != nullptr) {
		return true;
	}
	if (info_inamic == getInfoPiesa(y + 1, x - 2) && dynamic_cast<Cal*>(piese[y + 1][x - 2]) != nullptr) {
		return true;
	}
	if (info_inamic == getInfoPiesa(y - 1, x + 2) && dynamic_cast<Cal*>(piese[y - 1][x + 2]) != nullptr) {
		return true;
	}
	if (info_inamic == getInfoPiesa(y - 1, x - 2) && dynamic_cast<Cal*>(piese[y - 1][x - 2]) != nullptr) {
		return true;
	}
	if (info_inamic == getInfoPiesa(y + 2, x + 1) && dynamic_cast<Cal*>(piese[y + 2][x + 1]) != nullptr) {
		return true;
	}
	if (info_inamic == getInfoPiesa(y + 2, x - 1) && dynamic_cast<Cal*>(piese[y + 2][x - 1]) != nullptr) {
		return true;
	}
	return false;
}

bool Tabla::isCasutaInSahDeRege(int x, int y, Culoare culoare) {
	if (culoare == Culoare::ALB && (abs(x - coordonate_rege_negru % 10) <= 1 && abs(y - coordonate_rege_negru / 10) <= 1)) {
		return true;
	}
	if (culoare == Culoare::NEGRU && (abs(x - coordonate_rege_alb % 10) <= 1 && abs(y - coordonate_rege_alb / 10) <= 1)) {
		return true;
	}
	return false;
}

bool Tabla::isCasutaInSah(int x, int y, Culoare culoare) {

	return isCasutaInSahDeRege(x, y, culoare) || isCasutaInSahDePion(x, y, culoare) || isCasutaInSahDeCal(x, y, culoare) ||
		isLinieInSah(x - 1, y, -1, 0, culoare) || isLinieInSah(x + 1, y, +1, 0, culoare) ||
		isLinieInSah(x, y + 1, 0, +1, culoare) || isLinieInSah(x, y - 1, 0, -1, culoare) ||
		isLinieInSah(x - 1, y - 1, -1, -1, culoare) || isLinieInSah(x + 1, y + 1, +1, +1, culoare) ||
		isLinieInSah(x - 1, y + 1, -1, +1, culoare) || isLinieInSah(x + 1, y - 1, +1, -1, culoare);
}

bool Tabla::isRegeInSah(Culoare culoare) {
	int coordonate_rege = (culoare == Culoare::ALB) ? coordonate_rege_alb : coordonate_rege_negru;

	int x_rege = coordonate_rege % 10;
	int y_rege = coordonate_rege / 10;

	if (x_rege > 7 || y_rege > 7) {
		return false;
	}

	return isCasutaInSah(x_rege, y_rege, culoare);
}

void Tabla::afisareEroare(const char* mesaj) {
	//resetareConsola();
	std::cout << "Atentie: " << mesaj << '\n';
	//afisareTabla();
}

bool Tabla::existaMutariPosibile(Culoare culoare) {
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			if (piese[i][j]->getCuloare() != culoare || dynamic_cast<SpatiuLiber*>(piese[i][j]) != nullptr) {
				continue;
			}

			Piesa* piesa_selectata = piese[i][j];
			int numar_mutari_valide = piesa_selectata->getNumarMutariValide(*this);
			for (int p = 0; p < numar_mutari_valide; p++) {
				int mutare = piesa_selectata->getMutare(p);

				int y_piesa_atacata = mutare / 10;
				int x_piesa_atacata = mutare % 10;
				if (x_piesa_atacata > 7 || y_piesa_atacata > 7) {
					continue;
				}

				Piesa* piesa_atacata = piese[y_piesa_atacata][x_piesa_atacata];

				if (isMutareInSah(piesa_selectata, piesa_atacata)) {
					continue; 
				}

				return true;
			}
		}
	}
	return false;
}

int Tabla::getTipPiesa(int y, int x) const{
	if (dynamic_cast<SpatiuLiber*>(piese[y][x]) != nullptr) {
		return 0;
	}
	if (piese[y][x]->getCuloare() == Culoare::ALB) {
		if (dynamic_cast<Pion*>(piese[y][x]) != nullptr) {
			return 11;
		}
		if (dynamic_cast<Tura*>(piese[y][x]) != nullptr) {
			return 12;
		}
		if (dynamic_cast<Cal*>(piese[y][x]) != nullptr) {
			return 13;
		}
		if (dynamic_cast<Nebun*>(piese[y][x]) != nullptr) {
			return 14;
		}
		if (dynamic_cast<Rege*>(piese[y][x]) != nullptr) {
			return 15;
		}
		if (dynamic_cast<Regina*>(piese[y][x]) != nullptr) {
			return 16;
		}
	} else{
		if (dynamic_cast<Pion*>(piese[y][x]) != nullptr) {
			return 21;
		}
		if (dynamic_cast<Tura*>(piese[y][x]) != nullptr) {
			return 22;
		}
		if (dynamic_cast<Cal*>(piese[y][x]) != nullptr) {
			return 23;
		}
		if (dynamic_cast<Nebun*>(piese[y][x]) != nullptr) {
			return 24;
		}
		if (dynamic_cast<Rege*>(piese[y][x]) != nullptr) {
			return 25;
		}
		if (dynamic_cast<Regina*>(piese[y][x]) != nullptr) {
			return 26;
		}
	}
	return 0;
}

bool Tabla::isJocFinalizat() {
	return joc_finalizat;
}

void Tabla::realizeazaRocada(Piesa* rege, int x_dest, int y_dest) {
	if (rege->getCuloare() == Culoare::ALB) {
		if (x_dest == 2) {
			Piesa* tura = piese[7][0];
			mutaPiesa(rege, piese[7][2]);
			mutaPiesa(tura, piese[7][3]);
		}
		else {
			Piesa* tura = piese[7][7];
			mutaPiesa(rege, piese[7][6]);
			mutaPiesa(tura, piese[7][5]);
		}
		rocada_mare_alb = false;
		rocada_mica_alb = false;
		return;
	}

	if (x_dest == 2) {
		Piesa* tura = piese[0][0];
		mutaPiesa(rege, piese[0][2]);
		mutaPiesa(tura, piese[0][3]);
	}
	else {
		Piesa* tura = piese[0][7];
		mutaPiesa(rege, piese[0][6]);
		mutaPiesa(tura, piese[0][5]);
	}
	rocada_mare_negru = false;
	rocada_mica_negru = false;
}

bool Tabla::isRocadaPosibila(int x_dest, int y_dest, Culoare culoare) {
	if (culoare == Culoare::ALB) {
		if (rocada_mare_alb && x_dest == 2 && y_dest == 7) {
			if (getInfoPiesa(7, 1) + getInfoPiesa(7, 2) + getInfoPiesa(7, 3) != 0) {
				return false;
			}
			if (isCasutaInSah(1, 7, culoare) || isCasutaInSah(2, 7, culoare) || isCasutaInSah(3, 7, culoare)) {
				return false;
			}
			if (dynamic_cast<Tura*>(piese[7][0]) == nullptr) {
				return false;
			}
			return true;
		}
		if (rocada_mica_alb && x_dest == 6 && y_dest == 7) {
			if (getInfoPiesa(7, 5) + getInfoPiesa(7, 6) != 0) {
				return false;
			}
			if (isCasutaInSah(5, 7, culoare) || isCasutaInSah(6, 7, culoare)) {
				return false;
			}
			if (dynamic_cast<Tura*>(piese[7][7]) == nullptr) {
				return false;
			}
			return true;
		}
		return false;
	}

	if (rocada_mare_negru && x_dest == 2 && y_dest == 0) {
		if (getInfoPiesa(0, 1) + getInfoPiesa(0, 2) + getInfoPiesa(0, 3) != 0) {
			return false;
		}
		if (isCasutaInSah(1, 0, culoare) || isCasutaInSah(2, 0, culoare) || isCasutaInSah(3, 0, culoare)) {
			return false;
		}
		if (dynamic_cast<Tura*>(piese[0][0]) == nullptr) {
			return false;
		}
		return true;
	}
	if (rocada_mica_negru && x_dest == 6 && y_dest == 0) {
		if (getInfoPiesa(0, 5) + getInfoPiesa(0, 6) != 0) {
			return false;
		}
		if (isCasutaInSah(5, 0, culoare) || isCasutaInSah(6, 0, culoare)) {
			return false;
		}
		if (dynamic_cast<Tura*>(piese[0][7]) == nullptr) {
			return false;
		}
		return true;
	}
	return false;
}