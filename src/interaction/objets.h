#pragma once

#include "NKCollision/NkColTypes.h"
#include "NKXR/NkXrPose.h"

namespace vr06 {

using nkentseu::float32;
using nkentseu::int32;
using nkentseu::xr::NkVec3f;
using nkentseu::xr::NkXrPose;
using nkentseu::xr::NkXrTime;

constexpr int32 AucunObjet = -1;

struct Objet {
    NkVec3f centre;
    NkVec3f demiDimensions;
};

// Les positions et la portée sont en mètres, dans l'espace de la scène.
int32 ObjetVise(const Objet* objets, int32 nombre, const NkXrPose& pose, float32 portee);

class Regard {
public:
    // Renvoie la cible seulement après plus d'une seconde de visée continue.
    int32 Actualiser(int32 cible, NkXrTime instant);

private:
    int32 cible_ = AucunObjet;
    NkXrTime depuis_ = 0;
};

class RegardStable {
public:
    int32 Actualiser(int32 cible, const NkVec3f& direction, NkXrTime instant,
                     bool teteEnMouvement);
    void Reinitialiser();

private:
    Regard regard_;
    int32 ancreObjet_ = AucunObjet;
    NkVec3f ancreDirection_{};
};

class Saisie {
public:
    // Conserver l'ordre des objets pendant une saisie.
    bool Prendre(const Objet* objets, int32 nombre, int32 cible, const NkXrPose& main);
    void Deplacer(Objet* objets, int32 nombre, const NkXrPose& main) const;
    void Poser();

private:
    int32 objet_ = AucunObjet;
    NkVec3f decalageLocal_;
};

} // namespace vr06
