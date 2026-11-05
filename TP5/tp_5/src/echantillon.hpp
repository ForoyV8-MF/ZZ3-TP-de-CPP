#ifndef ECHANTILLON_HPP_2026
#define ECHANTILLON_HPP_2026

#include <stdexcept>

#include "valeur.hpp"

class Echantillon
{
    private : std::vector<Valeur> collec_values;

    public :

        using iterator = std::vector<Valeur>::iterator;
        using const_iterator = std::vector<Valeur>::const_iterator;

        Echantillon();

        int getTaille() const;
        Valeur getMinimum() const;
        Valeur getMaximum() const;
        Valeur & getValeur(int);

        void ajouter(double);
};

class MinMaxException : std::domain_error
{
    // private : std::string message;
    public :
        MinMaxException();
        MinMaxException(std::string);
    //     const char * what() const noexcept override;
};

class Comparatrice
{
    public :
        Comparatrice() = default;
        bool operator()(const Valeur &, const Valeur &) const noexcept;
};

#endif
