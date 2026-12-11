#include "cabinet.h"

#include "NKFileSystem/NkFile.h"
#include "NKMath/NKMath.h"

#include <stdio.h>
#include <string.h>

namespace vr06 {
namespace {

using namespace nkentseu;
using namespace nkentseu::math;

const char* Fichiers[] = {"fauteuil", "lampe", "chariot", "tabouret", "lavabo"};
const char* Noms[] = {"Fauteuil", "Lampe", "Chariot", "Tabouret", "Lavabo"};
const char* Explications[] = {
    "Le fauteuil bascule pour que le dentiste voie mieux tes dents.",
    "La lampe eclaire doucement l'endroit que le dentiste regarde.",
    "Le chariot garde les outils a portee de main.",
    "Le tabouret permet au dentiste de s'asseoir pres de toi.",
    "Le lavabo sert a se laver les mains.",
};

void AjouterBoite(NkVector<Forme>& formes, NkVec3f centre, NkVec3f taille, Teinte couleur) {
    if (taille.x > 0.f && taille.y > 0.f && taille.z > 0.f) {
        formes.PushBack({Primitive::Boite, centre, taille, 0.f, couleur});
    }
}

void SegmentMur(NkVector<Forme>& salle, bool horizontal, float axe, float debut, float fin,
                float bas, float haut) {
    constexpr float epaisseur = 0.11f;
    constexpr float separation = 1.02f;
    const auto bande = [&](float y0, float y1, Teinte couleur) {
        const float milieu = (debut + fin) * 0.5f;
        const float y = (y0 + y1) * 0.5f;
        if (horizontal) {
            AjouterBoite(salle, {milieu, y, axe}, {fin - debut, y1 - y0, epaisseur}, couleur);
        } else {
            AjouterBoite(salle, {axe, y, -milieu}, {epaisseur, y1 - y0, fin - debut}, couleur);
        }
    };
    if (bas < separation) {
        bande(bas, NkMin(haut, separation), Teinte::Sauge);
    }
    if (haut > separation) {
        bande(NkMax(bas, separation), haut, Teinte::Blanc);
    }
}

bool LireMeuble(const NkString& chemin, Meuble& meuble, Objet& objet, float x, float nord) {
    NkFile fichier(chemin.CStr());
    if (!fichier.IsOpen()) {
        return false;
    }

    NkVec3f minimum{1e6f, 1e6f, 1e6f};
    NkVec3f maximum{-1e6f, -1e6f, -1e6f};
    for (const auto& ligne : fichier.ReadLines()) {
        if (ligne.Empty()) {
            continue;
        }
        char type[16]{};
        char couleur[16]{};
        Forme forme{};
        if (sscanf(ligne.CStr(), "%15s %f %f %f %f %f %f %f %15s", type, &forme.centre.x,
                   &forme.centre.y, &forme.centre.z, &forme.taille.x, &forme.taille.y,
                   &forme.taille.z, &forme.rotation, couleur) != 9 ||
            !(forme.taille.x > 0.f && forme.taille.y > 0.f && forme.taille.z > 0.f)) {
            return false;
        }
        if (strcmp(type, "boite") == 0) {
            forme.primitive = Primitive::Boite;
        } else if (strcmp(type, "cylindre") == 0) {
            forme.primitive = Primitive::Cylindre;
        } else if (strcmp(type, "sphere") == 0) {
            forme.primitive = Primitive::Sphere;
        } else {
            return false;
        }

        const char* couleurs[] = {"blanc", "creme", "sauge", "bleu",
                                  "acier", "ocre",  "vitre", "fonce"};
        int index = 0;
        while (index < static_cast<int>(Teinte::Repere) &&
               strcmp(couleurs[index], couleur) != 0) {
            ++index;
        }
        if (index == static_cast<int>(Teinte::Repere)) {
            return false;
        }
        forme.teinte = static_cast<Teinte>(index);
        meuble.formes.PushBack(forme);

        const auto volume = DemiEtendue(forme);
        for (int axe = 0; axe < 3; ++axe) {
            minimum[axe] = NkMin(minimum[axe], forme.centre[axe] - volume[axe]);
            maximum[axe] = NkMax(maximum[axe], forme.centre[axe] + volume[axe]);
        }
    }
    if (meuble.formes.Empty()) {
        return false;
    }

    meuble.centreLocal = (minimum + maximum) * 0.5f;
    objet = {NkVec3f{x, 0.f, -nord} + meuble.centreLocal, (maximum - minimum) * 0.5f};
    return true;
}

} // namespace

NkVec3f DemiEtendue(const Forme& forme) {
    const auto angle = nkentseu::math::NkAngle::FromDeg(forme.rotation);
    const float cosinus = nkentseu::math::NkAbs(nkentseu::math::NkCos(angle.Rad()));
    const float sinus = nkentseu::math::NkAbs(nkentseu::math::NkSin(angle.Rad()));
    const auto demi = forme.taille * 0.5f;
    return {demi.x * cosinus + demi.y * sinus, demi.x * sinus + demi.y * cosinus, demi.z};
}

bool Cabinet::Charger(const nkentseu::NkString& dossier) {
    const auto chemin = dossier + "/plan.txt";
    nkentseu::NkFile fichier(chemin.CStr());
    if (!fichier.IsOpen()) {
        return false;
    }
    const auto lignes = fichier.ReadLines();
    if (lignes.Size() != 3 + NombreMeubles) {
        return false;
    }

    float porteX, porteL, porteH, fenetreX, fenetreL, fenetreBas, fenetreH;
    if (sscanf(lignes[0].CStr(), "%f %f %f", &largeur, &profondeur, &hauteur) != 3 ||
        sscanf(lignes[1].CStr(), "%f %f %f", &porteX, &porteL, &porteH) != 3 ||
        sscanf(lignes[2].CStr(), "%f %f %f %f", &fenetreX, &fenetreL, &fenetreBas, &fenetreH) !=
            4 ||
        !(largeur > 0.f && profondeur > 0.f && hauteur > 0.f && porteX >= 0.f && porteL > 0.f &&
          porteH > 0.f && porteX + porteL <= largeur && porteH <= hauteur && fenetreX >= 0.f &&
          fenetreL > 0.f && fenetreBas >= 0.f && fenetreH > 0.f &&
          fenetreX + fenetreL <= largeur && fenetreBas + fenetreH <= hauteur)) {
        return false;
    }
    for (int index = 0; index < NombreMeubles; ++index) {
        char identifiant[16]{};
        float x, nord;
        if (sscanf(lignes[3 + index].CStr(), "%15s %f %f", identifiant, &x, &nord) != 3 ||
            strcmp(identifiant, Fichiers[index]) != 0 ||
            !LireMeuble(dossier + "/" + Fichiers[index] + ".objet", meubles[index],
                        objets[index], x, nord)) {
            return false;
        }
        const auto& objet = objets[index];
        if (!(objet.centre.x - objet.demiDimensions.x >= 0.f &&
              objet.centre.x + objet.demiDimensions.x <= largeur &&
              objet.centre.z - objet.demiDimensions.z >= -profondeur &&
              objet.centre.z + objet.demiDimensions.z <= 0.f)) {
            return false;
        }
        meubles[index].nom = Noms[index];
        meubles[index].explication = Explications[index];
    }

    AjouterBoite(salle, {largeur / 2, -0.06f, -profondeur / 2}, {largeur, 0.12f, profondeur},
                 Teinte::Creme);
    AjouterBoite(salle, {largeur / 2, hauteur + 0.06f, -profondeur / 2},
                 {largeur, 0.12f, profondeur}, Teinte::Blanc);
    SegmentMur(salle, false, -0.055f, 0.f, profondeur, 0.f, hauteur);
    SegmentMur(salle, false, largeur + 0.055f, 0.f, profondeur, 0.f, hauteur);

    const float nord = -profondeur - 0.055f;
    SegmentMur(salle, true, nord, 0.f, fenetreX, 0.f, hauteur);
    SegmentMur(salle, true, nord, fenetreX + fenetreL, largeur, 0.f, hauteur);
    SegmentMur(salle, true, nord, fenetreX, fenetreX + fenetreL, 0.f, fenetreBas);
    SegmentMur(salle, true, nord, fenetreX, fenetreX + fenetreL, fenetreBas + fenetreH,
               hauteur);
    AjouterBoite(salle, {fenetreX + fenetreL / 2, fenetreBas + fenetreH / 2, nord},
                 {fenetreL, fenetreH, 0.06f}, Teinte::Vitre);
    AjouterBoite(salle, {fenetreX + fenetreL / 2, fenetreBas + fenetreH / 2, nord + 0.04f},
                 {0.045f, fenetreH, 0.045f}, Teinte::Blanc);
    AjouterBoite(salle, {fenetreX + fenetreL / 2, fenetreBas, nord + 0.07f},
                 {fenetreL + 0.10f, 0.045f, 0.18f}, Teinte::Blanc);

    constexpr float sud = 0.055f;
    SegmentMur(salle, true, sud, 0.f, porteX, 0.f, hauteur);
    SegmentMur(salle, true, sud, porteX + porteL, largeur, 0.f, hauteur);
    SegmentMur(salle, true, sud, porteX, porteX + porteL, porteH, hauteur);
    AjouterBoite(salle, {porteX + porteL / 2, porteH / 2, sud}, {porteL, porteH, 0.045f},
                 Teinte::Blanc);
    AjouterBoite(salle, {porteX + porteL - 0.10f, 0.99f, 0.01f}, {0.13f, 0.04f, 0.07f},
                 Teinte::Acier);

    // Trois repères à 0, 0,5 et 1 m sur la règle au mur ouest.
    AjouterBoite(salle, {0.012f, 0.055f, -1.08f}, {0.025f, 0.060f, 1.00f}, Teinte::Repere);
    for (float repere : {-0.58f, -1.08f, -1.58f}) {
        AjouterBoite(salle, {0.026f, 0.095f, repere}, {0.026f, 0.07f, 0.018f}, Teinte::Fonce);
    }
    return true;
}

} // namespace vr06
