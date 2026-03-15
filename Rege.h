#ifndef CLASS_Rege_H
#define CLASS_Rege_H

#include "Piesa.h"

class Rege : public Piesa {

public:
	Rege(int, int, Culoare);
	void afisare(std::ostream&) const override;
	void calcMutariValide(const Tabla&) override;
};

#endif
