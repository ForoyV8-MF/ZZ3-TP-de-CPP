#ifndef COMPARATEUR_HPP_2026
#define COMPARATEUR_HPP_2026

#include "classe.hpp"

class ComparateurQuantite
{ public : bool operator()(const Classe &, const Classe &) const; };

#endif
