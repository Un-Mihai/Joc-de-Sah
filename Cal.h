#ifndef CLASS_CAL_H
#define CLASS_CAL_H

#include "Piesa.h"

class Cal : public Piesa {

public:
	Cal(int, int, Culoare);
	void afisare(std::ostream&) const override;
	void calcMutariValide(const Tabla&) override;
};

#endif
