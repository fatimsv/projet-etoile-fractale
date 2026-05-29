#include "Etoile.h"
#include <sstream>

static const double PI = 3.14159265358979323846;

// Constructeur

Etoile::Etoile(const Vecteur2D &centre,
               double rayonExterne,
               double rayonInterne,
               unsigned long couleurCoeur_,
               unsigned long couleurBord_)
    : couleurCoeur(couleurCoeur_), couleurBord(couleurBord_)
{
    double angleEntreBranches = 2.0 * PI / NB_BRANCHES;
    double angle0 = -PI / 2.0; // une pointe vers le haut

    for (int i = 0; i < NB_BRANCHES; ++i)
    {
        double angleExt = angle0 + i * angleEntreBranches;
        double angleInt = angleExt + angleEntreBranches / 2.0;

        Vecteur2D dirExt = Vecteur2D::creePolaire(angleExt);
        Vecteur2D dirInt = Vecteur2D::creePolaire(angleInt);

        polygone[2 * i]     = centre + dirExt * rayonExterne;
        polygone[2 * i + 1] = centre + dirInt * rayonInterne;
    }
}

// Transformations

const Etoile Etoile::translation(const Vecteur2D &v) const
{
    Etoile res(*this);
    for (int i = 0; i < NB_SOMMETS; ++i)
        res.polygone[i] = polygone[i] + v;
    return res;
}

const Etoile Etoile::homothetie(const Vecteur2D &centre, const double &rapport) const
{
    Etoile res(*this);
    for (int i = 0; i < NB_SOMMETS; ++i)
    {
        Vecteur2D u = polygone[i] - centre;
        res.polygone[i] = centre + u * rapport;
    }
    return res;
}

const Etoile Etoile::rotation(const Vecteur2D &centre, const double &angle) const
{
    Etoile res(*this);

    double c = std::cos(angle);
    double s = std::sin(angle);

    for (int i = 0; i < NB_SOMMETS; ++i)
    {
        Vecteur2D u = polygone[i] - centre;
        Vecteur2D v(u.x * c - u.y * s, u.x * s + u.y * c);
        res.polygone[i] = centre + v;
    }
    return res;
}

//Affichage texte

Etoile::operator std::string() const
{
    std::ostringstream oss;
    oss << "Etoile( coeur=" << couleurCoeur
        << ", bord=" << couleurBord
        << ", sommets=[";
    for (int i = 0; i < NB_SOMMETS; ++i)
    {
        oss << "(" << polygone[i].x << "," << polygone[i].y << ")";
        if (i + 1 < NB_SOMMETS) oss << ", ";
    }
    oss << "])";
    return oss.str();
}

std::ostream &operator<<(std::ostream &o, const Etoile &etoile)
{
    return o << (std::string)etoile;
}
