#ifndef CLASS_SPATIULIBER_H
#define CLASS_SPATIULIBER_H

#include "Piesa.h"

class SpatiuLiber : public Piesa{
public:
	SpatiuLiber(int, int, Culoare);
	void afisare(std::ostream&) const override;
	void calcMutariValide(const Tabla&) override;
};

#endif