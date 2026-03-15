#ifndef CLASS_TURA_H
#define CLASS_TURA_H

#include "Piesa.h"

class Tura : public Piesa {

public:
	Tura(int, int, Culoare);
	void afisare(std::ostream&) const override;
	void calcMutariValide(const Tabla&) override;
	void parcurgeLinie(int, int, int, int, const Tabla&);
};

#endif
