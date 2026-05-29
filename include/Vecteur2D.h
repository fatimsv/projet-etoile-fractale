/*
 * Vecteur2D.h
 *
 *  Created on: 7 nov. 2025
 *      Author: Dom
 */

#ifndef OUTILS_VECTEUR2D_H_
#define OUTILS_VECTEUR2D_H_
#include <string>
#include<sstream>
#include <cmath>

using namespace std;

class Vecteur2D
{
public:

double x,y;

explicit Vecteur2D( const double & u = 0, const double & v = 0): x(u), y(v)
{ /* rien à faire */}

/**
 * générer la doc : utiliser doxygen
 *
 * crée le vecteur sous forme polaire : (cos alfa, sin alfa)
 *
 * Vecteur2D u = Vecteur2D::creePolaire(alfa);
 *
 * */
static const Vecteur2D creePolaire( const double & alfa)
{
return Vecteur2D(cos(alfa),sin(alfa));
}

/** crée polaire unitaire */

explicit operator string() const 		// indique que la fct operator string()
								// n'a pas le droit de modifier this
{
ostringstream o;

o <<"( " << x << ", " << y << ")";

return o.str();
}
/*
 * norme
 * */

//-------------- opérations algébriques --------------

const Vecteur2D operator + (const Vecteur2D & v) const
{
return Vecteur2D(x+v.x,y+v.y);
}

const Vecteur2D operator*(const double & a) const
{
return Vecteur2D (a*x, a*y);
}

const Vecteur2D operator/(const double & a) const
{
return *this * (1/a);
}

const Vecteur2D & operator += (const Vecteur2D & v) 	// pas de const à droite car
														// on modifie this
{
x += v.x;
y += v.y;

return *this;
}

const Vecteur2D & operator *=(const double & a)
{
x *= a;
y *= a;

return *this;
}

/** - unaire */

const Vecteur2D operator - () const
{
return Vecteur2D(-x,-y);
}

const Vecteur2D operator- (const Vecteur2D & v) const
{
return *this + -v;
}

const Vecteur2D rotationDirecteQuartDeTour() const
{
return Vecteur2D(-y,x);
}

/** produit scalaire */
double operator*(const Vecteur2D & v) const { return x*v.x + y*v.y; }

/**
 * produit au sens des nombres complexes
 * */
const Vecteur2D operator ^(const Vecteur2D & v) const
{
return Vecteur2D(x*v.x - y*v.y, x*v.y + y*v.x);
}


double normeCarree() const
{
return *this * *this;
}

double norme() const { return sqrt( normeCarree());}

/** argument au sens des nombres complexes */
double arg() const { return atan2(y,x); }

/**
 * double d = Vecteur2D::det(u1,u2);
 *
 *
 * */
static double det(const Vecteur2D & v1, const Vecteur2D & v2)
{
return v1.x*v2.y - v1.y*v2.x;
}



//Vecteur2D::angleOriente(v1,v2)

/**
 * résultat exprimé en rad dans l'intervalle [-PI,PI]
 * */
static double angleOriente( const Vecteur2D & v1, const Vecteur2D & v2)
{
// v1*v2 = |v1|*|v2|*cos(v1,v2)
// dét(v1,v2) = |v1|*|v2|*sin(v1,v2)
Vecteur2D u1 = v1 / v1.norme(); // à présent u1 est unitaire donc |u1| = 1
Vecteur2D u2 = v2 / v2.norme(); // à présent u2 est unitaire donc |u2| = 1

double cosu1u2 = u1*u2;
double sinu1u2 = det(u1,u2);

return atan2(sinu1u2,cosu1u2);
}

}; // fin de la classe Vecteur2D

inline ostream & operator << ( ostream & o, const Vecteur2D & v)
{
o << (string)v; // operator << (o,v); récursion infinie
return o;
}

inline const Vecteur2D operator*( const double & a, const Vecteur2D & v)
{
return v*a;
}

#endif /* OUTILS_VECTEUR2D_H_ */