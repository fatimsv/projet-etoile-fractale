/*
* Segment.h
 *
 *  Created on: 29 oct. 2025
 *      Author: Dom
 */

#ifndef OUTILS_SEGMENT_H_
#define OUTILS_SEGMENT_H_

#include <Vecteur2D.h>
#include <Disque.h>

class Segment
{
public:

    /**
     * dessine le segment [A1,A2] sur matrice avec l'épaisseur epaisseur (en pixels) et la couleur couleur.
     * Les coordonnées sont dans le repère image
     *
     * */
    template <int NOMBRE_COLONNES>
    static void dessine( const Vecteur2D & A1, const Vecteur2D & A2, const int epaisseur, const unsigned long couleur,
            unsigned long matrice[][NOMBRE_COLONNES], const int nombreLignes)
    {
        Vecteur2D A1A2 = A2-A1;
        double d = A1A2.norme();
        Vecteur2D u = A1A2/d;
        double pas = 0.5*epaisseur;
        int e = d/pas;
        Vecteur2D dp = pas*u;
        int i;
        Vecteur2D p;
        for (i = 1, p = A1; i <= e; ++i, p += dp) Disque::dessine<NOMBRE_COLONNES>(p,pas,couleur,matrice,nombreLignes);
    }



};


/*template <int NOMBRE_COLONNES>
static void dessine( const Vecteur2D & centre, const double & rayon, const unsigned long couleur,
        unsigned long matrice[][NOMBRE_COLONNES], const int nombreLignes)*/


#endif /* OUTILS_SEGMENT_H_ */