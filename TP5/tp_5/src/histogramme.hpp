#ifndef HISTOGRAMME_H_2026
#define HISTOGRAMME_H_2026

#include <vector>
#include <set>
#include <functional>

#include "classe.hpp"
#include "echantillon.hpp"

template <typename T = std::less<Classe>>
class Histogramme
{
    private : std::set<Classe> collec_classes;

    public :
        Histogramme();
        Histogramme(double, double, int);

        std::set<Classe> & getClasses();

        void ajouter(Valeur &);
        void ajouter(Echantillon &);

        using const_iterator = std::set<Classe>::const_iterator;
};

template <typename T>
Histogramme<T>::Histogramme() : Histogramme<T>(0.0, 0.0, 1) {}

template <typename T>
Histogramme<T>::Histogramme(double bot, double top, int occurences)
{
    if ((bot < top) && (occurences > 0))
    {
        double step = (top - bot) / occurences;

        for (int i = 0; i < occurences; i++)
            collec_classes.emplace(bot + i*step, bot + (i+1)*step);
    }
}

template <typename T>
std::set<Classe> & Histogramme<T>::getClasses() { return collec_classes; }

template <typename T>
void Histogramme<T>::ajouter(Valeur & added)
{

    // Lorsque l'on passe à set<>, les begin() et end() renvoient dorénavant forcément des const;
    Histogramme<T>::const_iterator that = collec_classes.begin();
    Histogramme<T>::const_iterator that_end = collec_classes.end();

    double bot_bound;
    double top_bound;

    double value = added.getNombre();

    while (that != that_end)
    {
        bot_bound = that->getBorneInf();
        top_bound = that->getBorneSup();

        if (value >= bot_bound && value < top_bound)
        {
            // Avec set<>, Il faut extraire la valeur pour la modifier, puis la ré-insérer. Sinon le trie ne s'actualise pas.
            auto extracted = collec_classes.extract(that);
            extracted.value().ajouter();
            collec_classes.insert(extracted.value());
            break;
        }

        that++;
    }
}

template <typename T>
void Histogramme<T>::ajouter(Echantillon & sample)
{
    for (int i = 0; i < sample.getTaille(); i++)
        ajouter(sample.getValeur(i));
}

#endif
