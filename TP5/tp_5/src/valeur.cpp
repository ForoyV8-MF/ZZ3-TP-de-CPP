#include "valeur.hpp"

Valeur::Valeur() : Valeur(0.0) {}
Valeur::Valeur(double val) : value(val) {}

double Valeur::getNombre() const { return value; }
void Valeur::setNombre(double val) { value = val; }

bool operator<(const Valeur & val1, const Valeur & val2)
{ return val1.getNombre() < val2.getNombre(); }

bool operator>(const Valeur & val1, const Valeur & val2)
{ return val1.getNombre() > val2.getNombre(); }
