#ifndef VALEUR_HPP_2026
#define VALEUR_HPP_2026

#include <vector>
#include <exception>
#include <string>

class Valeur
{
    private : double value;

    public :
        Valeur();
        Valeur(double value);
        double getNombre() const;
        void setNombre(double value);

        friend bool operator<(const Valeur &, const Valeur &);
        friend bool operator>(const Valeur &, const Valeur &);
};

#endif
