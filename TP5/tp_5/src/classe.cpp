#include "classe.hpp"

#include <string>
#include <ostream>

Classe::Classe() : Classe(0.0, 0.0) {}
Classe::Classe(double a, double b) : BorneInf(a), BorneSup(b), quantite(0) {}

double Classe::getBorneInf() const { return BorneInf; }
double Classe::getBorneSup() const { return BorneSup; }
unsigned int Classe::getQuantite() const { return quantite; }

void Classe::setBorneInf(double bound) { BorneInf = bound; }
void Classe::setBorneSup(double bound) { BorneSup = bound; }
void Classe::setQuantite(int quantity) { quantite = quantity; }

void Classe::ajouter() { quantite++; }

bool operator<(const Classe & C1, const Classe & C2)
// { return C1.getQuantite() < C2.getQuantite(); }
{ return C1.getBorneInf() < C2.getBorneInf(); } // --> Il ne faut pas raisonner sur la quantité, sinon set<>::emplace() considère les éléments comme identiques car QUANTITE = 0 AU DEBUT.

bool operator>(const Classe & C1, const Classe & C2)
// { return C1.getQuantite() > C2.getQuantite(); }
{ return C1.getBorneSup() > C2.getBorneSup(); }

// std::ostream & operator<<(std::ostream & ss, const Classe & C)
// {
//     ss << '[' << C.getBorneInf() << ', ' << C.getBorneSup()
//     << '] = ' << C.getQuantite();
//     return ss;
// }
