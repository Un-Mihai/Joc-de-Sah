#ifndef CLASS_REGINA_H
#define CLASS_REGINA_H

#include "Piesa.h"

class Regina : public Piesa {

public:
	Regina(int, int, Culoare);
	void afisare(std::ostream&) const override;
	void parcurgeLinie(int, int, int, int, const Tabla&);
	void calcMutariValide(const Tabla&) override;
};

#endif
