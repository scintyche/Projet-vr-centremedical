#include "objets.h"

#include "NKCollision/NkColTests.h"

namespace vr06 {

int32 ObjetVise(const Objet* objets, int32 nombre, const NkXrPose& pose, float32 portee) {
    using namespace nkentseu::collision;

    NkRay3D rayon;
    rayon.origin = pose.position;
    rayon.dir = nkentseu::xr::NkXrForward(pose.orientation);
    rayon.maxT = portee;

    int32 proche = AucunObjet;
    for (int32 index = 0; index < nombre; ++index) {
        const auto& objet = objets[index];
        NkRayHit3D impact;
        if (NkRayAABB3D(rayon, objet.centre - objet.demiDimensions,
                        objet.centre + objet.demiDimensions, impact) &&
            (proche == AucunObjet || impact.t < rayon.maxT)) {
            proche = index;
            rayon.maxT = impact.t;
        }
    }
    return proche;
}

int32 Regard::Actualiser(int32 cible, NkXrTime instant) {
    if (cible != cible_ || instant < depuis_) {
        cible_ = cible;
        depuis_ = instant;
    }
    return instant - depuis_ > 1'000'000'000 ? cible_ : AucunObjet;
}

void RegardStable::Reinitialiser() {
    regard_ = {};
    ancreObjet_ = AucunObjet;
}

int32 RegardStable::Actualiser(int32 cible, const NkVec3f& direction, NkXrTime instant,
                               bool teteEnMouvement) {
    if (teteEnMouvement || cible == AucunObjet) {
        Reinitialiser();
        return AucunObjet;
    }
    if (cible != ancreObjet_ || direction.Dot(ancreDirection_) < 0.9994f) {
        regard_ = {};
        ancreObjet_ = cible;
        ancreDirection_ = direction;
    }
    return regard_.Actualiser(cible, instant);
}

bool Saisie::Prendre(const Objet* objets, int32 nombre, int32 cible, const NkXrPose& main) {
    if (objet_ != AucunObjet || cible < 0 || cible >= nombre) {
        return false;
    }
    objet_ = cible;
    decalageLocal_ = main.Inverted().Transform(objets[cible].centre);
    return true;
}

void Saisie::Deplacer(Objet* objets, int32 nombre, const NkXrPose& main) const {
    if (objet_ >= 0 && objet_ < nombre) {
        objets[objet_].centre = main.Transform(decalageLocal_);
    }
}

void Saisie::Poser() { objet_ = AucunObjet; }

} // namespace vr06
