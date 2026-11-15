#include "comparateur.hpp"

bool ComparateurQuantite::operator()(const Classe & C1, const Classe & C2) const {
    bool result;

    if (C1.getQuantite() != C2.getQuantite()) result = C1.getQuantite() < C2.getQuantite();
    else result = C1.getBorneInf() < C2.getBorneInf();

    return result;
}
