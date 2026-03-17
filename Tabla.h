#ifndef CLASS_TABLA_H
#define CLASS_TABLA_H

#include "Piesa.h"
#include "Culoare.h"


class Tabla {
private:
	Piesa* piese[8][8];
	bool joc_finalizat;
	bool albul_la_rand;
	int coordonate_rege_alb;
	int coordonate_rege_negru;

	bool rocada_mica_alb;
	bool rocada_mare_alb;
	bool rocada_mica_negru;
	bool rocada_mare_negru;

public:
	Tabla();
	~Tabla() = default;
	int getInfoPiesa(int, int) const;
	int getTipPiesa(int, int) const;
	void verificaMutare(int, int, int, int);
	bool isJocFinalizat();

private:
	void afisareEroare(const char*);
	void afisareTabla();
	void citesteMutari();
	void resetareConsola();
	void mutaPiesa(Piesa*, Piesa*);
	void realizeazaRocada(Piesa*, int, int);
	bool isCasutaInSah(int, int, Culoare);
	bool isCasutaInSahDePion(int, int, Culoare);
	bool isCasutaInSahDeCal(int, int, Culoare);
	bool isCasutaInSahDeRege(int, int, Culoare);
	bool isMutareInSah(Piesa*, Piesa*);
	bool isRegeInSah(Culoare);
	bool isLinieInSah(int, int, int, int, Culoare);
	bool existaMutariPosibile(Culoare);
	bool isRocadaPosibila(int, int, Culoare);

};

#endif
