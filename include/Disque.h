/*
 * Disque.h
 *
 *  Created on: 22 oct. 2025
 *      Author: Dom
 */

#ifndef OUTILS_DISQUE_H_
#define OUTILS_DISQUE_H_

#include <cmath>
#include <Vecteur2D.h>

using namespace std;

class Disque
{
public:

//appartient

/**
 * TACHE : dessine sur matrice le disque D de centre centre et de rayon rayon. D est peint avec la couleur unie couleur
 * Toutes les coordonnées sont dans le repère image
 *
 *
 *
 * */
template <int NOMBRE_COLONNES>
static void dessine( const Vecteur2D & centre, const double & rayon, const unsigned long couleur,
		unsigned long matrice[][NOMBRE_COLONNES], const int nombreLignes)
{
double r2 = rayon*rayon;
Vecteur2D diago(rayon,rayon);
Vecteur2D coinBD = centre + diago;
Vecteur2D coinHG = centre - diago;
													//cerr<<"coinHG = " << coinHG << ", coinBD = " << coinBD << endl;
int m = nombreLignes - 1;
int n = NOMBRE_COLONNES-1;

int iMin = max<double>(0.0,coinHG.x);
int iMax = min<double>(m,coinBD.x);

int jMin = max<double>(0.0,coinHG.y);
int jMax = min<double>(n,coinBD.y);
													//cerr<<"iMin = " << iMin <<", iMax = " << iMax <<", jMin = " << jMin <<", jMax = " << jMax << endl;
int i,j;

for ( i = iMin; i <= iMax; ++i)
for ( j = jMin; j <= jMax; ++j)
	{
	Vecteur2D p(i,j);
	double d2 = (p - centre).normeCarree();

	if (d2 <= r2)
	   matrice[i][j] = couleur;
	}
}

/**
 * TACHE : dessine sur matrice le disque D de centre centre et de rayon rayon. D est peint avec un bord.
 * Le bord a une épaisseur épaisseur et il est peint avec la couleur couleurBord.
 * L'intérieur du disque est peint avec la couleur couleurCoeur
 * Toutes les coordonnées sont dans le repère image
 *
 *
 *
 * */
template <int NOMBRE_COLONNES>
static void dessine( const Vecteur2D & centre, const double & rayon, const double & epaisseurBord,
					 const unsigned long couleurCoeur, const unsigned long couleurBord,
					 unsigned long matrice[][NOMBRE_COLONNES], const int nombreLignes)
{
double rayonCoeur = rayon - epaisseurBord;

dessine<NOMBRE_COLONNES>( centre,      rayon,  couleurBord, matrice, nombreLignes);

dessine<NOMBRE_COLONNES>( centre, rayonCoeur, couleurCoeur, matrice, nombreLignes);
}

};



#endif /* OUTILS_DISQUE_H_ */