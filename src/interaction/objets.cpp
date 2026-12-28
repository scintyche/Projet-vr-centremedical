#include "objets.h"
#include "NKMath/NKMath.h"


namespace vr06 {

namespace {

// Intervalles d'entrée et de sortie du rayon dans les trois bandes du volume.
bool Intersection(NkVec3f origine, NkVec3f direction, const Objet& objet,
                  float32 portee, float32& distance) {
    const auto minimum = objet.centre - objet.demiDimensions;
    const auto maximum = objet.centre + objet.demiDimensions;
    float32 entree = 0.f;
    float32 sortie = portee;
    for (int axe = 0; axe < 3; ++axe) {
        if (nkentseu::math::NkAbs(direction[axe]) <= 1e-6f) {
            if (origine[axe] < minimum[axe] || origine[axe] > maximum[axe]) {
                return false;
            }
            continue;
        }
        const float32 a = (minimum[axe] - origine[axe]) / direction[axe];
        const float32 b = (maximum[axe] - origine[axe]) / direction[axe];
        entree = nkentseu::math::NkMax(entree, nkentseu::math::NkMin(a, b));
        sortie = nkentseu::math::NkMin(sortie, nkentseu::math::NkMax(a, b));
        if (sortie < entree) {
            return false;
        }
    }
    distance = entree;
    return true;
}

} // namespace

int32 ObjetVise(const Objet* objets, int32 nombre, const NkXrPose& pose, float32 portee) {
    if (!objets || nombre <= 0 || portee <= 0.f) {
        return AucunObjet;
    }
    const auto direction = nkentseu::xr::NkXrForward(pose.orientation);
    int32 proche = AucunObjet;
    float32 limite = portee;
    for (int32 index = 0; index < nombre; ++index) {
        float32 distance = 0.f;
        if (Intersection(pose.position, direction, objets[index], limite, distance) &&
            (proche == AucunObjet || distance < limite)) {
            proche = index;
            limite = distance;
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
