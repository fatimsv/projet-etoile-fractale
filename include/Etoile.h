#ifndef ETOILE_H
#define ETOILE_H

#include <string>
#include <ostream>
#include <cmath>
#include <algorithm>

#include <Vecteur2D.h>

class Etoile
{
public:
    static const int NB_BRANCHES = 7;
    static const int NB_SOMMETS  = 2 * NB_BRANCHES;

    unsigned long couleurCoeur;   // intérieur
    unsigned long couleurBord;    // bord (rose ou = coeur si bord invisible)
    Vecteur2D polygone[NB_SOMMETS];

    Etoile(const Vecteur2D &centre,
           double rayonExterne,
           double rayonInterne,
           unsigned long couleurCoeur,
           unsigned long couleurBord);

    const Etoile translation(const Vecteur2D &v) const;
    const Etoile homothetie(const Vecteur2D &centre, const double &rapport) const;
    const Etoile rotation(const Vecteur2D &centre, const double &angle) const;

    template <int NOMBRE_COLONNES>
    void dessine(unsigned long matrice[][NOMBRE_COLONNES],
                 const int nombreLignes) const;

    operator std::string() const;
};

std::ostream &operator<<(std::ostream &o, const Etoile &etoile);

//couleurs

inline unsigned char chanR(unsigned long c) { return (unsigned char)((c >> 24) & 0xFF); }
inline unsigned char chanG(unsigned long c) { return (unsigned char)((c >> 16) & 0xFF); }
inline unsigned char chanB(unsigned long c) { return (unsigned char)((c >>  8) & 0xFF); }
inline unsigned char chanA(unsigned long c) { return (unsigned char)((c      ) & 0xFF); }

inline unsigned long packRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255)
{
    return ((unsigned long)r << 24)
         | ((unsigned long)g << 16)
         | ((unsigned long)b <<  8)
         |  (unsigned long)a;
}

inline unsigned long lerpRGBA(unsigned long c1, unsigned long c2, double t)
{
    t = std::clamp(t, 0.0, 1.0);

    auto lerpU8 = [&](unsigned char a, unsigned char b) -> unsigned char {
        return (unsigned char)std::lround((1.0 - t) * a + t * b);
    };

    unsigned char r = lerpU8(chanR(c1), chanR(c2));
    unsigned char g = lerpU8(chanG(c1), chanG(c2));
    unsigned char b = lerpU8(chanB(c1), chanB(c2));
    unsigned char a = lerpU8(chanA(c1), chanA(c2));

    return packRGBA(r, g, b, a);
}

//  Géométrie: point dans polygone + distance au contour

// point (x,y) dans polygone
inline bool pointDansPolygone(double x, double y, const Vecteur2D *poly, int n)
{
    bool inside = false;

    for (int i = 0, j = n - 1; i < n; j = i++)
    {
        double xi = poly[i].x;
        double yi = poly[i].y;
        double xj = poly[j].x;
        double yj = poly[j].y;

        bool intersect = ((yi > y) != (yj > y)) &&
                         (x < (xj - xi) * ((y - yi) / (yj - yi)) + xi);

        if (intersect) inside = !inside;
    }

    return inside;
}

// distance point P à segment [A,B]
inline double distancePointSegment(const Vecteur2D &P, const Vecteur2D &A, const Vecteur2D &B)
{
    Vecteur2D AB = B - A;
    double ab2 = AB.normeCarree();
    if (ab2 <= 1e-12) return (P - A).norme();

    double t = ((P - A) * AB) / ab2;  // projection
    t = std::clamp(t, 0.0, 1.0);

    Vecteur2D H = A + AB * t;
    return (P - H).norme();
}

// distance minimale au contour du polygone
inline double distanceAuContour(const Vecteur2D &P, const Vecteur2D *poly, int n)
{
    double dmin = 1e100;
    for (int i = 0; i < n; ++i)
    {
        const Vecteur2D &A = poly[i];
        const Vecteur2D &B = poly[(i + 1) % n];
        dmin = std::min(dmin, distancePointSegment(P, A, B));
    }
    return dmin;
}

//  Dessin avec gradient proportionnel à la taille de l'étoile

template <int NOMBRE_COLONNES>
void Etoile::dessine(unsigned long matrice[][NOMBRE_COLONNES],
                     const int nombreLignes) const
{
    // 1) bounding box (optim)
    double xmin = polygone[0].x, xmax = polygone[0].x;
    double ymin = polygone[0].y, ymax = polygone[0].y;

    for (int i = 1; i < NB_SOMMETS; ++i)
    {
        xmin = std::min(xmin, polygone[i].x);
        xmax = std::max(xmax, polygone[i].x);
        ymin = std::min(ymin, polygone[i].y);
        ymax = std::max(ymax, polygone[i].y);
    }

    int xMin = std::max(0, (int)std::floor(xmin));
    int xMax = std::min(nombreLignes - 1, (int)std::ceil(xmax));
    int yMin = std::max(0, (int)std::floor(ymin));
    int yMax = std::min(NOMBRE_COLONNES - 1, (int)std::ceil(ymax));

    // 2) centre+ rayon externe approx => épaisseur proportionnelle
    Vecteur2D centre(0, 0);
    for (int i = 0; i < NB_SOMMETS; ++i) centre += polygone[i];
    centre = centre / (double)NB_SOMMETS;
    double rExt = (polygone[0] - centre).norme();

    // épaisseur du gradient proportionnelle à la taille de l'étoile
    double epaisseurBord = 0.17 * rExt;
    epaisseurBord = std::max(3.0, std::min(epaisseurBord, 25.0));

    // 3) remplissage + gradient
    for (int x = xMin; x <= xMax; ++x)
    {
        for (int y = yMin; y <= yMax; ++y)
        {
            Vecteur2D P(x + 0.5, y + 0.5);
            if (!pointDansPolygone(P.x, P.y, polygone, NB_SOMMETS))
                continue;
            double d = distanceAuContour(P, polygone, NB_SOMMETS);
            if (d <= epaisseurBord)
            {
                double t = d/epaisseurBord;
                t = t * t;
                matrice[x][y] = lerpRGBA(couleurBord, couleurCoeur, t);
            }
            else
            {
                matrice[x][y] = couleurCoeur;
            }
        }
    }
}

#endif // ETOILE_H
