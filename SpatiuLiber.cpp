#include "SpatiuLiber.h"

SpatiuLiber::SpatiuLiber(int x, int y, Culoare culoare) : Piesa(x, y, culoare){}

void SpatiuLiber::afisare(std::ostream& os) const{
	os << " ";
}

void SpatiuLiber::calcMutariValide(const Tabla& tabla){
	return;
}