#include "echantillon.hpp"

#include <algorithm>

Echantillon::Echantillon() : collec_values(std::vector<Valeur>()) {}

int Echantillon::getTaille() const
{ return collec_values.size(); }

Valeur Echantillon::getMinimum() const
{
    if (getTaille() > 0)
        // Solution 1 : operator<
        // return *std::min_element(collec_values.begin(), collec_values.end());
        // Solution 2 : Classe Comparatrice
            return *std::min_element(collec_values.begin(), collec_values.end(), Comparatrice());
    else
        throw std::domain_error("Taille nulle");
}
Valeur Echantillon::getMaximum() const
{
    if (getTaille() > 0)
        // Solution 3 : Lambda Expression
        return *std::max_element(collec_values.begin(), collec_values.end(),
             [] (const Valeur & X, const Valeur & Y){ return (X.getNombre() < Y.getNombre()); } );
    else
        throw std::domain_error("Taille nulle");
}

Valeur & Echantillon::getValeur(int i)
{
    if (i >= 0 && i < getTaille())
        return collec_values[i];
    else
        throw std::out_of_range("Hors de portée");
}

void Echantillon::ajouter(double added) { collec_values.push_back(Valeur(added)); }

MinMaxException::MinMaxException() : std::domain_error("Aucun Message") {}
MinMaxException::MinMaxException(std::string missive) : std::domain_error(missive) {}

// const char * MinMaxException::what() const noexcept
// { return message.c_str(); }

bool Comparatrice::operator()(const Valeur & val1, const Valeur & val2) const noexcept
{ return val1.getNombre() < val2.getNombre(); }
