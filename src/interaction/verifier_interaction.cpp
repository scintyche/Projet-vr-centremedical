#include "objets.h"

#include <stdio.h>

int main() {
    using namespace vr06;

    // Boîtes synthétiques pour tester les interactions hors de la scène.
    const NkVec3f demiDimensions{0.3f, 0.3f, 0.3f};
    Objet objets[] = {
        {{0.f, 0.f, -4.f}, demiDimensions},
        {{1.f, 0.f, -2.f}, demiDimensions},
        {{0.f, 0.f, -2.f}, demiDimensions},
        {{-1.f, 0.f, -2.f}, demiDimensions},
        {{0.f, 1.f, -2.f}, demiDimensions},
    };

    constexpr int32 nombre = 5;
    NkXrPose main;
    Regard regard;
    Saisie saisie;
    const int32 cible = ObjetVise(objets, nombre, main, 5.f);
    if (cible != 2 || ObjetVise(objets, nombre, main, 1.f) != AucunObjet) {
        fputs("Echec de selection par rayon.\n", stderr);
        return 1;
    }
    RegardStable stable;
    const NkVec3f avant{0.f, 0.f, -1.f};
    const NkVec3f enRotation{0.1f, 0.f, -0.994987f};
    if (stable.Actualiser(cible, avant, 0, false) != AucunObjet ||
        stable.Actualiser(cible, enRotation, 1'100'000'000, true) != AucunObjet ||
        stable.Actualiser(cible, avant, 1'200'000'000, false) != AucunObjet ||
        stable.Actualiser(cible, avant, 2'200'000'000, false) != AucunObjet ||
        stable.Actualiser(cible, avant, 2'200'000'001, false) != cible ||
        stable.Actualiser(cible, enRotation, 2'300'000'000, false) != AucunObjet) {
        fputs("Echec du filtre de rotation du regard.\n", stderr);
        return 1;
    }
    if (regard.Actualiser(cible, 0) != AucunObjet ||
        regard.Actualiser(cible, 1'000'000'000) != AucunObjet ||
        regard.Actualiser(cible, 1'050'000'000) != cible ||
        regard.Actualiser(AucunObjet, 1'100'000'000) != AucunObjet ||
        regard.Actualiser(cible, 1'150'000'000) != AucunObjet) {
        fputs("Echec de la temporisation du regard.\n", stderr);
        return 1;
    }
    if (!saisie.Prendre(objets, nombre, cible, main) ||
        saisie.Prendre(objets, nombre, 0, main)) {
        fputs("Echec de saisie.\n", stderr);
        return 1;
    }
    main.position.x = 1.f;
    saisie.Deplacer(objets, nombre, main);
    saisie.Poser();
    main.position.x = 2.f;
    saisie.Deplacer(objets, nombre, main);
    if (objets[cible].centre.x != 1.f || objets[cible].centre.z != -2.f) {
        fputs("Echec du deplacement ou de la pose.\n", stderr);
        return 1;
    }
    puts("Selection, rotation ignoree, regard prolonge, saisie, deplacement et pose : OK.");
    return 0;
}
