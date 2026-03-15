#ifndef CLASS_PION_H
#define CLASS_PION_H

#include "Piesa.h"

class Pion : public Piesa{

public:
	Pion(int, int, Culoare);
	void afisare(std::ostream&) const override;
	void calcMutariValide(const Tabla&) override;
};

#endif
