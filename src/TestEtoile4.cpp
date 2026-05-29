// Anna NOJIC et Fatima ISSAEV L2

#include <iostream>
#include <string>
#include <cmath>
#include <memory>

#include "OutilsCreationImage.h"
#include "Etoile.h"




static void appliqueCouleursNiveau(Etoile& e,
                                  int niveau,
                                  int niveauMax,
                                  unsigned long couleurVert,
                                  unsigned long couleurBlanc,
                                  unsigned long couleurBord)
{
    // Couleur du coeur selon niveau (impair=vert, pair=blanc)
    e.couleurCoeur = (niveau % 2 == 1) ? couleurVert : couleurBlanc;

    // Bord rose pour tous les niveaux SAUF niveauMax
    if (niveau == niveauMax)
        e.couleurBord = e.couleurCoeur;   // bord invisible
    else
        e.couleurBord = couleurBord;      // rose
}

static double calcScaleLocal(int niveau, double scaleChild)
{
    double scaleLocal = scaleChild;
    if (niveau == 4)
        scaleLocal *= 0.60;
    return scaleLocal;
}

static double calcMarge(double margeFactor, double rExt)
{
    return margeFactor * rExt;
}

//sert à orienter correctement l’étoile enfant sur une branche du parent
static double calcAngleInner0(const Etoile& enfantBase,
                              const Vecteur2D& centreEtoile,
                              int indexPointeInterieure) {
    Vecteur2D inner0 = enfantBase.polygone[indexPointeInterieure] - centreEtoile;
    return inner0.arg();
}

static int choisitBranches(int niveau,
                           const Etoile& e,
                           const Vecteur2D& centreEtoile,
                           const Vecteur2D& centreGlobal,
                           const Vecteur2D& centreParent,
                           double marge,
                           int ks[5]) {
    int nbK = 0;
    bool utiliser4 = (niveau == 2 || niveau == 3 || niveau == 4);

    if (!utiliser4)
    {
        for (int k = 0; k < Etoile::NB_BRANCHES; ++k) ks[nbK++] = k;
        return nbK;
    }
    else
    {
        // niveaux 3 et 4 : on garde les 4 branches qui s'éloignent le plus du centreParent
        struct Cand { int k; double score; };
        Cand cands[5];

        for (int k = 0; k < Etoile::NB_BRANCHES; ++k)
        {
            Vecteur2D sommet = e.polygone[2 * k];
            Vecteur2D vTarget = sommet - centreEtoile;

            Vecteur2D dir = vTarget / vTarget.norme();
            Vecteur2D pointCible = sommet + dir * marge;

            double d2 = (pointCible - centreParent).normeCarree();
            cands[k] = {k, d2};
        }

        // Plus le score est grand, plus cette branche est loin du parent
        for (int i = 0; i < 5; ++i)
            for (int j = i + 1; j < 5; ++j)
                if (cands[j].score > cands[i].score)
                {
                    Cand tmp = cands[i];
                    cands[i] = cands[j];
                    cands[j] = tmp;
                }

        for (int i = 0; i < 4; ++i) ks[nbK++] = cands[i].k;
//on garde celles qui s'eloignent le +
        return nbK;
    }
}
//placer une étoile enfant sur la branche k du parent avec une marge et avec la bonne orientation
static Etoile placeEnfantSurBranche(const Etoile& parent,
                                   const Etoile& enfantBase,
                                   const Vecteur2D& centreEtoile,
                                   int k,
                                   int indexPointeInterieure,
                                   double angleInner0,
                                   double marge)
{
    Vecteur2D sommetParent = parent.polygone[2 * k];
    Vecteur2D vTarget = sommetParent - centreEtoile;

    double angleTarget = vTarget.arg();
    double deltaAngle = angleTarget - angleInner0;

    Etoile enfantRot = enfantBase.rotation(centreEtoile, deltaAngle);

    Vecteur2D innerApres = enfantRot.polygone[indexPointeInterieure];
    Vecteur2D dir = vTarget / vTarget.norme();
    Vecteur2D pointCible = sommetParent + dir * marge;

    Vecteur2D deplacement = pointCible - innerApres;

    return enfantRot.translation(deplacement);
}

static Vecteur2D calcCentre(const Etoile& e)
{
    Vecteur2D centre(0, 0);
    for (int i = 0; i < Etoile::NB_SOMMETS; ++i) centre += e.polygone[i];
    return centre / (double)Etoile::NB_SOMMETS;
}

// Récursion fractale

template <int T>
static void dessineFractale(
    const Etoile &etoile,
    const Vecteur2D &centreEtoile,
    const Vecteur2D &centreGlobal,
    const Vecteur2D &centreParent,
    int niveau,
    unsigned long image[][T],
    int nombreLignes,
    int niveauMax,
    double scaleChild,
    double margeFactor,
    unsigned long couleurVert,
    unsigned long couleurBlanc,
    unsigned long couleurBord

)
{
    const int INDEX_POINTE_INTERIEURE = 1;

    // Couleurs + dessin
    Etoile e = etoile;
    appliqueCouleursNiveau(e, niveau, niveauMax, couleurVert, couleurBlanc, couleurBord);
    e.dessine<T>(image, nombreLignes);

    // Arrêt
    if (niveau == niveauMax) return;

    // Taille/homothétie/marge
    double rExt = (e.polygone[0] - centreEtoile).norme();
    double scaleLocal = calcScaleLocal(niveau, scaleChild);
    Etoile enfantBase = e.homothetie(centreEtoile, scaleLocal);
    double marge = calcMarge(margeFactor, rExt);

    // angle de la pointe intérieure de référence
    double angleInner0 = calcAngleInner0(enfantBase, centreEtoile, INDEX_POINTE_INTERIEURE);

    // Choix des branches
    int ks[5];
    int nbK = choisitBranches(niveau, e, centreEtoile, centreGlobal, centreParent, marge, ks);

    // Placement + récursion
    for (int idx = 0; idx < nbK; ++idx)
    {
        int k = ks[idx];

        Etoile enfantFinal = placeEnfantSurBranche(
            e, enfantBase, centreEtoile, k, INDEX_POINTE_INTERIEURE, angleInner0, marge
        );

        Vecteur2D centreEnfant = calcCentre(enfantFinal);

        dessineFractale<T>(enfantFinal, centreEnfant,
                           centreGlobal,
                           centreEtoile,
                           niveau + 1,
                           image, nombreLignes,
                           niveauMax,
                           scaleChild, margeFactor,
                           couleurVert, couleurBlanc, couleurBord);
    }
}

int main()
{
    std::cout << "Creation d'une image fractale avec des etoiles..." << std::endl;

    const double PI = 3.14159265358979323846;
    const int T = 800;

    auto imagePtr = std::make_unique<unsigned long[]>(T * T);
    auto image = reinterpret_cast<unsigned long (*)[T]>(imagePtr.get());

    unsigned long bleuFond = packRGBA(0, 0, 120);
    for (int i = 0; i < T; ++i)
        for (int j = 0; j < T; ++j)
            image[i][j] = bleuFond;

    Vecteur2D centre(T / 2.0, T / 2.0);

    // couleur etoile
    unsigned long vertCoeur  = packRGBA(126, 249, 255);
    unsigned long blancCoeur = packRGBA(255, 255, 255);
    unsigned long roseBord   = packRGBA(249, 104, 21);

    // rayons de l'etoile
    const double rayonExterne = 0.175 * T;
    const double rayonInterne = (60.0 / 140.0) * rayonExterne;

    Etoile grande(centre, rayonExterne, rayonInterne, vertCoeur, roseBord);

    // rotation des etoiles
    const double theta = -18.0 * PI / 180.0;
    grande = grande.rotation(centre, theta);

    // nb de fois qu'on applique la recursion
    const int niveauMax = 6;
    const double scaleChild = 0.45;
    const double margeFactor = 0.68;

    // appel initial
    dessineFractale<T>(grande,
                       centre, centre, centre,
                       1,
                       image, T,
                       niveauMax,
                       scaleChild, margeFactor,
                       vertCoeur, blancCoeur, roseBord);

    OutilsCreationImage::creeImage("..\\images_crees\\etoiles_fractale3anfa.bmp", image, T);
    std::cout << "Image generee : ..\\images_crees\\etoiles_fractale3.bmp" << std::endl;

    return 0;
}
