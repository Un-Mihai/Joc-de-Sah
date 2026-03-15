#ifndef CLASS_PIESA_H
#define CLASS_PIESA_H

#include<iostream>
#include "Culoare.h"

class Tabla;


class Piesa {

protected:
	int x, y;
	Culoare culoare;
	int mutari_valide[28];
	int numar_mutari_valide;
public:
	Piesa(int, int, Culoare);
	virtual ~Piesa() = default;
	friend std::ostream& operator << (std::ostream&, const Piesa&);
	Culoare getCuloare();
	int getX();
	int getY();
	void setCoord(int, int);
	int getNumarMutariValide(const Tabla&);
	int getMutare(int);
	bool verificareMutare(int, int, const Tabla& tabla);

private:
	virtual void afisare(std::ostream&) const = 0;
	virtual void calcMutariValide(const Tabla& tabla) = 0;
};


#endif