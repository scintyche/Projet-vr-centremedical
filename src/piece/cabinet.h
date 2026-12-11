#pragma once

#include "../interaction/objets.h"

#include "NKContainers/Sequential/NkVector.h"
#include "NKContainers/String/NkString.h"

namespace vr06 {

constexpr int NombreMeubles = 5;

enum class Primitive { Boite, Cylindre, Sphere };
enum class Teinte { Blanc, Creme, Sauge, Bleu, Acier, Ocre, Vitre, Fonce, Repere, Nombre };

struct Forme {
    Primitive primitive;
    NkVec3f centre;
    NkVec3f taille;
    float rotation;
    Teinte teinte;
};

NkVec3f DemiEtendue(const Forme& forme);

struct Meuble {
    nkentseu::NkVector<Forme> formes;
    NkVec3f centreLocal;
    const char* nom;
    const char* explication;
};

struct Cabinet {
    float largeur;
    float profondeur;
    float hauteur;
    nkentseu::NkVector<Forme> salle;
    Meuble meubles[NombreMeubles];
    Objet objets[NombreMeubles];

    bool Charger(const nkentseu::NkString& dossier);
};

}  // namespace vr06
