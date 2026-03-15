#ifndef CLASS_NEBUN_H
#define CLASS_NEBUN_H

#include "Piesa.h"

class Nebun : public Piesa {

public:
	Nebun(int, int, Culoare);
	void afisare(std::ostream&) const override;
	void calcMutariValide(const Tabla&) override;
	void parcurgeDiagonala(int, int, int, int, const Tabla&);
};

#endif
