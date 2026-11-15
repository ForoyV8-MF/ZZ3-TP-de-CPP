#ifndef CLASSE_HPP_2026
#define CLASSE_HPP_2026

class Classe
{
    private :
        double BorneInf;
        double BorneSup;
        int quantite;

    public :

        Classe();
        Classe(double, double);

        double getBorneInf() const;
        double getBorneSup() const;
        unsigned int getQuantite() const;

        void setBorneInf(double);
        void setBorneSup(double);
        void setQuantite(int);

        void ajouter();

        friend bool operator<(const Classe &, const Classe &);
        friend bool operator>(const Classe &, const Classe &);

};

#endif
