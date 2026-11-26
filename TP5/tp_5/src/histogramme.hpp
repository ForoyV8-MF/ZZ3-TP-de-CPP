#ifndef HISTOGRAMME_H_2026
#define HISTOGRAMME_H_2026

#include <iostream>
#include <vector>
#include <set>
#include <functional>
#include <map>

#include "classe.hpp"
#include "echantillon.hpp"

template <typename T = std::less<Classe>>
class Histogramme
{
    private :
        std::set<Classe, T> collec_classes;
        std::multimap<const Classe, Valeur> collec_pairs;

    public :
        using const_iterator = std::set<Classe, T>::const_iterator;

        Histogramme();
        Histogramme(double, double, int);
        template <typename U> Histogramme(Histogramme<U> &);

        std::set<Classe, T> & getClasses();
        std::set<Classe, T> & getClasses() const;
        std::multimap<const Classe, Valeur> & getValeurs();
        auto getValeurs(const Classe &);

        void ajouter(double);
        void ajouter(Valeur &);
        void ajouter(Echantillon &);

        template <typename U> Histogramme<U> & operator=(const Histogramme<U> &);
        // friend std::ostream & operator<<(std::ostream &, const Histogramme<T> &);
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
template <typename U> // C'est important de séparer
Histogramme<T>::Histogramme(Histogramme<U> & copied)
{
    for (const Classe & C : copied.getClasses())
        collec_classes.insert(C);
}

template <typename T>
std::set<Classe, T> & Histogramme<T>::getClasses() { return collec_classes; }

template <typename T>
std::set<Classe, T> & Histogramme<T>::getClasses() const { return collec_classes; }

template <typename T>
std::multimap<const Classe, Valeur> & Histogramme<T>::getValeurs() { return collec_pairs; }

template <typename T>
auto Histogramme<T>::getValeurs(const Classe & classe)
{
    auto range = collec_pairs.equal_range(classe);
    return range;
}

template <typename T>
void Histogramme<T>::ajouter(double value) { Valeur added(value); ajouter(added); }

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
            // Pour la multimap
            collec_pairs.insert(std::pair{extracted.value(), added});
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

template <typename T>
template <typename U> // C'est important de séparer
Histogramme<U> & Histogramme<T>::operator=(const Histogramme<U> & copied)
{ copier(copied); return copied; }

template <typename T>
std::ostream & operator<<(std::ostream & ss, const Histogramme<T> & h1)
{
    for (const Classe & C : h1.getClasses())
        ss << C << std::endl;
    return ss;
}

#endif
