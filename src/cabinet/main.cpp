#include "../piece/cabinet.h"
#include "../interface/panneau.h"
#include "son.h"
#include "visite.h"

#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKFileSystem/NkFile.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Tools/Offscreen/NkOffscreenTarget.h"
#include "NKRenderer/Tools/Render2D/NkRender2D.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKRenderer/Tools/Text/NkTextRenderer.h"
#include "NKTime/NkChrono.h"
#include "NKWindow/NKWindow.h"
#include "NKWindow/EntryPoints/NkWindowsDesktop.h"
#include "NKXR/NKXR.h"

#include <stdio.h>

namespace {

using namespace nkentseu;
using namespace nkentseu::math;
using namespace nkentseu::renderer;
using namespace nkentseu::xr;
using namespace vr06;

constexpr NkVec3f Couleurs[] = {
    {0.88f, 0.85f, 0.77f}, {0.70f, 0.59f, 0.47f}, {0.35f, 0.51f, 0.43f},
    {0.09f, 0.34f, 0.36f}, {0.57f, 0.64f, 0.66f}, {0.78f, 0.43f, 0.13f},
    {0.63f, 0.80f, 0.85f}, {0.14f, 0.19f, 0.20f}, {0.93f, 0.69f, 0.27f},
};

struct RenduCabinet {
    NkMeshHandle maillages[3];
    NkVec3f centres[3];
    NkVec3f etendues[3];
    NkMatInstHandle materiaux[static_cast<int>(Teinte::Nombre)];

    bool Initialiser(NkRenderer& rendu) {
        auto& mesh = *rendu.GetMeshSystem();
        maillages[0] = mesh.GetCube();
        maillages[1] = mesh.GetCylinder(24);
        maillages[2] = mesh.GetSphere(16, 24);
        for (int index = 0; index < 3; ++index) {
            if (!maillages[index].IsValid()) {
                return false;
            }
            const auto& limites = mesh.GetBounds(maillages[index]);
            etendues[index] = limites.max - limites.min;
            if (!(etendues[index].x > 0.f && etendues[index].y > 0.f &&
                  etendues[index].z > 0.f)) {
                return false;
            }
            centres[index] = (limites.min + limites.max) * 0.5f;
        }
        auto& mat = *rendu.GetMaterials();
        for (int index = 0; index < static_cast<int>(Teinte::Nombre); ++index) {
            auto* instance = mat.CreateInstance(mat.DefaultPBR());
            if (!instance) {
                return false;
            }
            instance->SetAlbedo(Couleurs[index])
                ->SetRoughness(0.76f)
                ->SetEmissive(Couleurs[index], 0.55f);
            materiaux[index] = instance->GetHandle();
        }
        return true;
    }

    NkDrawCall3D Preparer(const Forme& forme, const NkVec3f& origine) const {
        const auto index = static_cast<int>(forme.primitive);
        const auto& e = etendues[index];
        const auto centre = origine + forme.centre;
        const auto demi = DemiEtendue(forme);
        NkDrawCall3D forme3D;
        forme3D.mesh = maillages[index];
        forme3D.material = materiaux[static_cast<int>(forme.teinte)];
        forme3D.transform = NkMat4f::Translation(centre) *
                            NkMat4f::RotationZ(NkAngle::FromDeg(forme.rotation)) *
                            NkMat4f::Scaling({forme.taille.x / e.x, forme.taille.y / e.y,
                                              forme.taille.z / e.z}) *
                            NkMat4f::Translation(-centres[index]);
        forme3D.aabb.min = centre - demi;
        forme3D.aabb.max = centre + demi;
        return forme3D;
    }

    void Dessiner(NkRender3D& rendu, const Forme& forme, const NkVec3f& origine = {}) const {
        rendu.Submit(Preparer(forme, origine));
    }
};

void Deplacement(const Cabinet& cabinet, const NkKeyboardInputState& clavier, NkXrPose& pose,
                 float secondes) {
    const auto touche = [&](NkKey key) { return clavier.IsKeyPressed(key); };
    const int avant = (touche(NkKey::NK_W) || touche(NkKey::NK_UP)) -
                      (touche(NkKey::NK_S) || touche(NkKey::NK_DOWN));
    const int droite = (touche(NkKey::NK_D) || touche(NkKey::NK_RIGHT)) -
                       (touche(NkKey::NK_A) || touche(NkKey::NK_LEFT));
    const auto axe = NkXrForward(pose.orientation);
    NkVec3f marche{axe.x, 0.f, axe.z};
    marche = marche.Normalized();
    const NkVec3f lateral{-marche.z, 0.f, marche.x};
    NkVec3f delta = marche * float(avant) + lateral * float(droite);
    if (delta.Len() > 0.01f) {
        delta = delta.Normalized() * (0.95f * secondes);
    }
    Objet personne{pose.position, {0.17f, 0.55f, 0.17f}};
    personne.centre.x = NkClamp(pose.position.x + delta.x, 0.18f, cabinet.largeur - 0.18f);
    if (PositionLibre(cabinet, personne)) {
        pose.position.x = personne.centre.x;
    }
    personne.centre.x = pose.position.x;
    personne.centre.z = NkClamp(pose.position.z + delta.z, -cabinet.profondeur + 0.18f, -0.18f);
    if (PositionLibre(cabinet, personne)) {
        pose.position.z = personne.centre.z;
    }
}

struct Options {
    bool essai = false;
    bool mesures = false;
    bool capture = false;
    bool stereo = false;
    NkGraphicsApi api = NkGraphicsApi::NK_GFX_API_DX11;
};

constexpr NkVec3f Panneau{0.90f, 1.53f, -3.52f};

bool RegardePanneau(const NkXrPose& pose) {
    const auto direction = NkXrForward(pose.orientation);
    if (direction.z >= -0.01f) {
        return false;
    }
    const float distance = (Panneau.z + 0.032f - pose.position.z) / direction.z;
    if (distance <= 0.f || distance > 4.2f) {
        return false;
    }
    const auto point = pose.position + direction * distance;
    return NkAbs(point.x - Panneau.x) < 0.55f && NkAbs(point.y - Panneau.y) < 0.19f;
}

class Affichage {
public:
    explicit Affichage(NkRenderer& moteur) : moteur_(moteur) {}
    ~Affichage() {
        for (auto*& oeil : yeux_) {
            if (oeil) {
                moteur_.DestroyOffscreen(oeil);
            }
        }
        if (capture_) {
            moteur_.DestroyOffscreen(capture_);
        }
    }

    bool Ouvrir(const Cabinet& cabinet, bool prendreImages) {
        if (!formes_.Initialiser(moteur_)) {
            return false;
        }
        for (const auto& forme : cabinet.salle) {
            decor_.PushBack(formes_.Preparer(forme, {}));
        }

        NkOffscreenDesc opt;
        opt.width = moteur_.GetWidth() / 2;
        opt.height = moteur_.GetHeight();
        opt.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
        for (auto*& oeil : yeux_) {
            oeil = moteur_.CreateOffscreen(opt);
            if (!oeil || !oeil->IsValid()) {
                return false;
            }
        }
        if (prendreImages) {
            opt.width = moteur_.GetWidth();
            opt.readback = true;
            capture_ = moteur_.CreateOffscreen(opt);
            if (!capture_ || !capture_->IsValid()) {
                return false;
            }
        }

        auto* texte = moteur_.GetTextRenderer();
        font_ = texte->LoadFont("C:/Windows/Fonts/segoeui.ttf", 23.f);
        if (!font_.IsValid()) {
            font_ = texte->GetDefaultFont();
        }
        return font_.IsValid();
    }

    bool Image(const Cabinet& cabinet, const Visite& visite, const NkXrPose& actif,
               const NkXrPose& accompagnant, const NkXrView* vues, const char* info,
               int objetVise, const InterfaceVisite& ui, float angleFauteuil, bool optimiser) {
        const uint32 largeur = moteur_.GetWidth();
        const uint32 hauteur = moteur_.GetHeight();
        if (yeux_[0]->GetWidth() != largeur / 2 || yeux_[0]->GetHeight() != hauteur) {
            moteur_.GetDevice()->WaitIdle();
            for (auto* oeil : yeux_) {
                if (!oeil->Resize(largeur / 2, hauteur)) {
                    return false;
                }
            }
            if (capture_ && !capture_->Resize(largeur, hauteur)) {
                return false;
            }
        }
        if (!moteur_.BeginFrame()) {
            return false;
        }
        auto* cmd = moteur_.GetCmd();
        const bool stereo = ui.stereo;
        const auto centre = (vues[0].position + vues[1].position) * 0.5f;
        const auto inverseSuivi = vues[0].orientation.Conjugate();
        NkMat4f projections[2];

        if (stereo) {
            for (int numero = 0; numero < 2; ++numero) {
                auto& cible = *yeux_[numero];
                const auto decalage = inverseSuivi * (vues[numero].position - centre);
                const auto position = actif.position + actif.orientation * decalage;
                const auto& fov = vues[numero].fov;
                auto scene = Scene(cabinet, visite, position, actif.orientation,
                                   cible.GetWidth(), cible.GetHeight());
                scene.camera.SetFovAsym(fov.angleLeft, fov.angleRight, fov.angleUp,
                                        fov.angleDown);
                projections[numero] = scene.camera.GetViewProj();
                Dessiner(cabinet, visite, accompagnant, scene, &cible, angleFauteuil,
                         optimiser);
            }
        } else {
            auto scene =
                Scene(cabinet, visite, actif.position, actif.orientation, largeur, hauteur);
            projections[0] = scene.camera.GetViewProj();
            Dessiner(cabinet, visite, accompagnant, scene, capture_, angleFauteuil, optimiser);
        }

        auto* dessin = moteur_.GetRender2D();
        auto* texte = moteur_.GetTextRenderer();
        // Les sprites et le HUD sont déjà exprimés en pixels depuis le coin supérieur gauche.
        cmd->SetViewport({0.f, 0.f, float(largeur), float(hauteur)});
        cmd->SetScissor({0, 0, int(largeur), int(hauteur)});
        dessin->Begin(cmd, largeur, hauteur);
        if (stereo || capture_) {
            const bool inverse = NkOffscreenStoredIsBottomUp(moteur_.GetConfig().api);
            const NkRectF uv = inverse ? NkRectF{0, 1, 1, -1} : NkRectF{0, 0, 1, 1};
            const NkVec4f filtre{1.f, 1.f, 1.f, 1.f};
            if (stereo) {
                dessin->DrawSprite({0, 0, largeur * 0.5f, float(hauteur)},
                                   yeux_[0]->GetColorResult(), filtre, uv);
                dessin->DrawSprite({largeur * 0.5f, 0, largeur * 0.5f, float(hauteur)},
                                   yeux_[1]->GetColorResult(), filtre, uv);
                dessin->FillRect({largeur * 0.5f - 1.f, 0, 2, float(hauteur)},
                                 {0.04f, 0.10f, 0.10f, 1.f});
            } else {
                dessin->DrawSprite({0, 0, float(largeur), float(hauteur)},
                                   capture_->GetColorResult(), filtre, uv);
            }
        }

        const float w = float(largeur);
        const float h = float(hauteur);
        const float viewport = stereo ? w / 2.f : w;
        for (int numero = 0; numero < (stereo ? 2 : 1); ++numero) {
            const NkVec4f clip =
                projections[numero] * NkVec4f{Panneau.x, Panneau.y, Panneau.z + 0.034f, 1.f};
            if (clip.w <= 0.06f) {
                continue;
            }
            const float x = clip.x / clip.w;
            const float y = clip.y / clip.w;
            if (NkAbs(x) >= 0.94f || NkAbs(y) >= 0.94f) {
                continue;
            }
            const float taille = NkClamp(42.f / clip.w, 9.f, 25.f);
            const float px = ((x + 1.f) * 0.5f + numero) * viewport;
            const float py = (1.f - y) * h * 0.5f;
            texte->DrawTextCentered(
                {px - 6.f * taille, py - taille, 12.f * taille, 2.f * taille}, "COMMANDES · E",
                font_, taille, ui.visePanneau ? 0xCEE19FFF : 0xFFFFFFFF);
        }

        const NkVec4f point = objetVise == AucunObjet ? NkVec4f{1, 1, 1, 0.85f}
                                                      : NkVec4f{0.95f, 0.69f, 0.28f, 1.f};
        if (!ui.pause) {
            const float x = stereo ? w * 0.25f : w * 0.5f;
            dessin->DrawCircle({x, h * 0.5f}, 6.f, point, 2.f, 16);
            if (stereo) {
                dessin->DrawCircle({w * 0.75f, h * 0.5f}, 6.f, point, 2.f, 16);
            }
        }
        DessinerInterface(*dessin, *texte, font_, w, h, ui, visite, info);
        dessin->End();
        moteur_.Present();
        moteur_.EndFrame();
        return true;
    }

    bool Capturer(const char* chemin) {
        moteur_.GetDevice()->WaitIdle();
        return capture_ && capture_->Capture(chemin);
    }

private:
    NkSceneContext Scene(const Cabinet& cabinet, const Visite& visite, NkVec3f position,
                         NkQuatf rotation, uint32 largeur, uint32 hauteur) const {
        NkSceneContext scene;
        scene.camera.SetPosition(position);
        scene.camera.SetTarget(position + NkXrForward(rotation));
        scene.camera.SetUp({0.f, 1.f, 0.f});
        scene.camera.SetAspect(largeur, hauteur);
        scene.camera.SetFOV(67.f);
        scene.camera.SetNearFar(0.04f, 25.f);
        NkLightDesc plafonnier;
        plafonnier.type = NkLightType::NK_POINT;
        plafonnier.position = {cabinet.largeur * 0.5f, cabinet.hauteur - 0.16f,
                               -cabinet.profondeur * 0.48f};
        plafonnier.range = 7.f;
        plafonnier.intensity = 7.f;
        scene.lights.PushBack(plafonnier);
        if (visite.lampeAllumee) {
            NkLightDesc lampe = plafonnier;
            lampe.position = cabinet.objets[1].centre + NkVec3f{-0.25f, 0.71f, 0.f};
            lampe.range = 3.7f;
            lampe.intensity = 9.f;
            lampe.color = {0.93f, 0.97f, 1.f};
            scene.lights.PushBack(lampe);
        }
        return scene;
    }

    void Dessiner(const Cabinet& cabinet, const Visite& visite, const NkXrPose& accompagnant,
                  const NkSceneContext& scene, NkOffscreenTarget* cible, float angleFauteuil,
                  bool optimiser) {
        auto& troisD = *moteur_.GetRender3D();
        auto* cmd = moteur_.GetCmd();
        if (cible) {
            cible->BeginCapture(cmd, true, {0.07f, 0.10f, 0.12f, 1.f}, true);
            troisD.OnResize(cible->GetWidth(), cible->GetHeight());
        }
        troisD.BeginScene(scene);
        if (optimiser) {
            troisD.SubmitMany(&decor_[0], (uint32)decor_.Size());
        } else {
            for (const auto& forme : cabinet.salle) {
                formes_.Dessiner(troisD, forme);
            }
        }

        for (int index = 0; index < NombreMeubles; ++index) {
            const auto origine =
                cabinet.objets[index].centre - cabinet.meubles[index].centreLocal;
            const auto& parties = cabinet.meubles[index].formes;
            for (usize partie = 0; partie < parties.Size(); ++partie) {
                Forme forme = parties[partie];
                if (index == 0 && angleFauteuil > 0.f && (partie == 3 || partie == 4)) {
                    constexpr NkVec3f charniere{0.08f, 0.70f, 0.f};
                    const auto rot = NkQuatf(NkAngle::FromDeg(angleFauteuil), {0, 0, 1});
                    forme.centre = charniere + rot * (forme.centre - charniere);
                    forme.rotation += angleFauteuil;
                }
                if (index == 1 && partie == 5) {
                    forme.teinte = visite.lampeAllumee ? Teinte::Blanc : Teinte::Fonce;
                }
                formes_.Dessiner(troisD, forme, origine);
            }
        }

        const auto tete = accompagnant.position;
        const auto devant = NkXrForward(accompagnant.orientation);
        formes_.Dessiner(troisD,
                         {Primitive::Sphere, tete, {0.21f, 0.26f, 0.21f}, 0.f, Teinte::Ocre});
        formes_.Dessiner(troisD, {Primitive::Cylindre,
                                  tete - NkVec3f{0, 0.37f, 0},
                                  {0.34f, 0.50f, 0.25f},
                                  0.f,
                                  Teinte::Bleu});
        formes_.Dessiner(troisD, {Primitive::Sphere,
                                  tete + devant * 0.10f,
                                  {0.10f, 0.085f, 0.10f},
                                  0.f,
                                  Teinte::Creme});
        formes_.Dessiner(
            troisD, {Primitive::Boite, Panneau, {1.10f, 0.38f, 0.055f}, 0.f, Teinte::Fonce});
        formes_.Dessiner(troisD, {Primitive::Boite,
                                  Panneau + NkVec3f{0, -0.14f, 0.032f},
                                  {0.99f, 0.025f, 0.012f},
                                  0.f,
                                  Teinte::Repere});

        if (cible) {
            troisD.Flush(cmd, cible->GetRP());
            cible->EndCapture(cmd);
            troisD.OnResize(moteur_.GetWidth(), moteur_.GetHeight());
        }
    }

    NkRenderer& moteur_;
    RenduCabinet formes_;
    NkVector<NkDrawCall3D> decor_;
    NkOffscreenTarget* yeux_[2]{};
    NkOffscreenTarget* capture_ = nullptr;
    NkFontHandle font_;
};

struct Controle {
    NkXrPose pose;
    float yaw;
    float pitch;
};

NkQuatf OrientationDroite(float yaw, float pitch) {
    return NkQuatf(NkMat4f::RotationY(NkAngle::FromRad(yaw)) *
                   NkMat4f::RotationX(NkAngle::FromRad(pitch)))
        .Normalized();
}

bool Orientation(Controle& visiteur, const NkKeyboardInputState& clavier, NkVec2f souris,
                 float secondes) {
    const float gauche = clavier.IsKeyPressed(NkKey::NK_J) - clavier.IsKeyPressed(NkKey::NK_L);
    const float haut = clavier.IsKeyPressed(NkKey::NK_I) - clavier.IsKeyPressed(NkKey::NK_K);
    const float dx = gauche * secondes - NkClamp(souris.x, -130.f, 130.f) * 0.0032f;
    const float dy = haut * secondes - NkClamp(souris.y, -130.f, 130.f) * 0.0032f;
    visiteur.yaw += dx;
    visiteur.pitch = NkClamp(visiteur.pitch + dy, -0.93f, 0.93f);
    visiteur.pose.orientation = OrientationDroite(visiteur.yaw, visiteur.pitch);
    return NkAbs(dx) > 0.00001f || NkAbs(dy) > 0.00001f;
}

NkXrPose PointDeVue(const Cabinet& cabinet, int etape) {
    const NkVec3f cameras[] = {
        {0.85f, 1.23f, -0.47f}, {1.20f, 1.26f, -1.22f}, {3.03f, 1.34f, -0.76f},
        {3.10f, 1.28f, -0.60f}, {0.83f, 1.21f, -1.09f}, {1.29f, 1.32f, -2.45f},
        {2.44f, 1.29f, -3.15f},
    };
    NkXrPose resultat;
    resultat.position = cameras[etape];
    const auto index = EtapeVisite(etape).instrument;
    NkVec3f cible = index == AucunObjet
                        ? NkVec3f{etape == 0 ? 2.57f : 0.82f, 0.97f, etape == 0 ? -2.55f : 0.f}
                        : cabinet.objets[index].centre;
    if (index == 1) {
        cible.y += 0.42f;
    }
    const auto dir = (cible - resultat.position).Normalized();
    resultat.orientation = OrientationDroite(
        NkAtan2(-dir.x, -dir.z), NkAtan2(dir.y, NkSqrt(dir.x * dir.x + dir.z * dir.z)));
    return resultat;
}

bool EssaiSauvegarde(Cabinet& cabinet) {
    const Visite attendu{3, false, true, 0.65f};
    const auto point = cabinet.objets[3].centre;
    if (!SauverVisite(cabinet, attendu, "vr06-verification.etat")) {
        return false;
    }
    cabinet.objets[3].centre.x += 0.20f;
    Visite lu;
    const bool valide = ChargerVisite(cabinet, lu, "vr06-verification.etat");
    return valide && lu.etape == attendu.etape && lu.lampeAllumee && !lu.fauteuilIncline &&
           NkAbs(cabinet.objets[3].centre.x - point.x) < 0.001f &&
           NkAbs(lu.volume - attendu.volume) < 0.001f;
}

bool Parcourir(NkWindow& fenetre, NkRenderer& rendu, Cabinet& cabinet, const Options& options) {
    Affichage affichage(rendu);
    if (!affichage.Ouvrir(cabinet, options.capture)) {
        return false;
    }
    const bool automatique = options.essai || options.mesures || options.capture;
    Sons sons;
    const bool audio = sons.Ouvrir();
    fprintf(stderr, "NKAudio WASAPI et sept WAV : %s\n", audio ? "OK" : "indisponibles");
    if (options.essai && !EssaiSauvegarde(cabinet)) {
        fputs("Échec du contrôle de sauvegarde/relecture.\n", stderr);
        return false;
    }

    NkXrSessionDesc desc;
    desc.window = &fenetre;
    desc.simulator.eyeHeightMeters = 1.18f;
    // NKXR fournit la géométrie stéréo ; le regard du visiteur suit les entrées de cette
    // fenêtre.
    desc.simulator.poseFixed = true;
    NkXrSession* session = NkXrSession::Create(desc);
    if (!session) {
        return false;
    }
    if (!session->Begin()) {
        NkXrSession::Destroy(session);
        return false;
    }

    Visite visite;
    Controle personas[] = {
        {{{0.82f, 1.18f, -0.39f}, {}}, -0.65f, -0.11f},
        {{{0.45f, 1.62f, -1.63f}, {}}, -0.72f, -0.16f},
    };
    for (auto& persona : personas) {
        persona.pose.orientation = OrientationDroite(persona.yaw, persona.pitch);
    }
    const NkXrSpace espace(NkXrSpaceType::NK_XR_SPACE_STAGE);
    NkChrono cadence;
    RegardStable regard;
    Saisie saisie;
    NkString message = "Cabinet fictif · Avance quand tu te sens prêt.";
    int objetTenu = AucunObjet;
    int actif = 0;
    int images = 0;
    InterfaceVisite ui;
    ui.stereo = options.stereo;
    ui.sourcesReelles = sons.SourcesReelles();
    ui.audioActif = audio;
    bool prediction = true;
    float angleFauteuil = 0.f;
    bool aide = false;
    bool termine = false;
    bool reussi = true;
    constexpr int ParMode = 84;
    constexpr int Chauffe = 24;
    constexpr int ModeEssai = 32;
    double total = 0.0;
    double minimum = 1e9;
    double maximum = 0.0;
    FILE* chiffres = options.mesures ? fopen("MESURES.csv", "w") : nullptr;
    if (chiffres) {
        fprintf(chiffres, "mode,prediction,cache,images,moyenne_ms,min_ms,max_ms\n");
    }

    while (fenetre.IsOpen() && !termine) {
        bool action = false;
        bool ecouter = false;
        bool sauvegarder = false;
        bool charger = false;
        NkVec2f souris{};
        const auto sonObjet = [&](int index) {
            sons.Jouer(index, cabinet.objets[index].centre);
        };
        const auto commander = [&](CommandeVisite commande) {
            if (commande == CommandeVisite::Panneau) {
                ui.panneau = !ui.panneau;
                return;
            }
            if (commande == CommandeVisite::Pause) {
                ui.pause = !ui.pause;
                sons.Pause(ui.pause);
                regard.Reinitialiser();
                return;
            }
            if (commande == CommandeVisite::MoinsFort || commande == CommandeVisite::PlusFort) {
                const float variation = commande == CommandeVisite::PlusFort ? 0.10f : -0.10f;
                visite.volume = NkClamp(visite.volume + variation, 0.f, 1.f);
                sons.Volume(visite.volume);
                return;
            }
            if (ui.pause) {
                return;
            }
            switch (commande) {
            case CommandeVisite::Suivant:
                visite.etape = NkMin(visite.etape + 1, NombreEtapes - 1);
                break;
            case CommandeVisite::Precedent:
                visite.etape = NkMax(visite.etape - 1, 0);
                break;
            case CommandeVisite::Fauteuil:
                visite.fauteuilIncline = !visite.fauteuilIncline;
                sonObjet(0);
                message = visite.fauteuilIncline ? "Le fauteuil s’incline."
                                                 : "Le fauteuil se redresse.";
                break;
            case CommandeVisite::Lampe:
                visite.lampeAllumee = !visite.lampeAllumee;
                sonObjet(1);
                message =
                    visite.lampeAllumee ? "La lampe est allumée." : "La lampe est éteinte.";
                break;
            case CommandeVisite::Ecouter:
                ecouter = true;
                break;
            case CommandeVisite::Turbine:
                sons.Jouer(NombreMeubles, cabinet.objets[2].centre);
                break;
            case CommandeVisite::Stereo:
                ui.stereo = !ui.stereo;
                break;
            case CommandeVisite::Parent:
                saisie.Poser();
                objetTenu = AucunObjet;
                actif = 1 - actif;
                ui.parent = actif != 0;
                regard.Reinitialiser();
                message = ui.parent ? "Point de vue du parent." : "Point de vue de l’enfant.";
                break;
            default:
                break;
            }
        };
        while (auto* evenement = NkEvents().PollEvent()) {
            termine |= evenement->GetType() == NkEventType::NK_WINDOW_CLOSE;
            if (automatique) {
                continue;
            }
            if (const auto* mouvement = evenement->As<NkMouseMoveEvent>()) {
                if (!ui.pause && mouvement->GetButtons().IsDown(NkMouseButton::NK_MB_RIGHT)) {
                    souris.x += float(mouvement->GetDeltaX());
                    souris.y += float(mouvement->GetDeltaY());
                }
            }
            if (const auto* clic = evenement->As<NkMouseButtonPressEvent>()) {
                if (clic->IsLeft()) {
                    const auto client = fenetre.GetSize();
                    if (!client.x || !client.y) {
                        continue;
                    }
                    const float x = float(clic->GetX()) * rendu.GetWidth() / client.x;
                    const float y = float(clic->GetY()) * rendu.GetHeight() / client.y;
                    commander(CliquerVisite(x, y, float(rendu.GetWidth()),
                                            float(rendu.GetHeight()), ui, visite));
                }
            }
            const auto* touche = evenement->As<NkKeyPressEvent>();
            if (!touche) {
                continue;
            }
            const auto cle = touche->GetKey();
            termine |= cle == NkKey::NK_ESCAPE;
            if (cle == NkKey::NK_F1) {
                aide = !aide;
            }
            if (cle == NkKey::NK_P) {
                commander(CommandeVisite::Pause);
            }
            if (cle == NkKey::NK_O) {
                commander(CommandeVisite::Panneau);
            }
            if (cle == NkKey::NK_Y) {
                commander(CommandeVisite::MoinsFort);
            }
            if (cle == NkKey::NK_U) {
                commander(CommandeVisite::PlusFort);
            }
            if (ui.pause) {
                continue;
            }
            if (cle == NkKey::NK_ENTER) {
                commander(CommandeVisite::Suivant);
            }
            if (cle == NkKey::NK_BACK) {
                commander(CommandeVisite::Precedent);
            }
            if (cle == NkKey::NK_F2) {
                commander(CommandeVisite::Stereo);
            }
            if (cle == NkKey::NK_F3) {
                commander(CommandeVisite::Fauteuil);
            }
            if (cle == NkKey::NK_F4) {
                commander(CommandeVisite::Lampe);
            }
            if (cle == NkKey::NK_F6) {
                commander(CommandeVisite::Turbine);
            }
            if (cle == NkKey::NK_F8) {
                prediction = !prediction;
            }
            if (cle == NkKey::NK_TAB) {
                commander(CommandeVisite::Parent);
            }
            action |= cle == NkKey::NK_SPACE;
            if (cle == NkKey::NK_E && RegardePanneau(personas[actif].pose)) {
                ui.panneau = true;
            } else {
                ecouter |= cle == NkKey::NK_E;
            }
            sauvegarder |= cle == NkKey::NK_F5;
            charger |= cle == NkKey::NK_F9;
        }
        if (termine) {
            break;
        }
        const auto client = fenetre.GetSize();
        if (fenetre.IsMinimized() || client.x < 1 || client.y < 1) {
            NkChrono::SleepMilliseconds(35);
            continue;
        }
        if (rendu.GetWidth() != client.x || rendu.GetHeight() != client.y) {
            rendu.OnResize(client.x, client.y);
        }
        if (options.essai) {
            const float w = float(rendu.GetWidth());
            const float h = float(rendu.GetHeight());
            if (images == 2) {
                commander(CliquerVisite(w - 135.f, 40, w, h, ui, visite));
            }
            if (images == 4) {
                commander(CliquerVisite(w - 135.f, 140, w, h, ui, visite));
            }
            if (images == 6) {
                commander(CliquerVisite(w - 135.f, 187, w, h, ui, visite));
            }
            if (images == 8 || images == 10) {
                commander(CliquerVisite(w - 164.f, h - 47.f, w, h, ui, visite));
            }
            if (images == 20) {
                fenetre.SetSize(1000, 610);
            }
        }

        const int mode = images / ParMode;
        if (options.mesures) {
            ui.stereo = mode >= 2;
            prediction = mode != 3;
        }
        if (options.essai) {
            ui.stereo = images >= ModeEssai / 2;
        }
        if (options.capture) {
            ui.stereo = false;
            visite.etape = images / 4;
            visite.lampeAllumee = visite.etape >= 2;
        }

        NkXrFrameState trame;
        if (!session->WaitFrame(trame) || !session->BeginFrame()) {
            reussi = false;
            break;
        }
        NkXrView vues[NK_XR_EYE_COUNT]{};
        const auto instant = prediction ? trame.predictedDisplayTime : NkXrSession::Now();
        const bool vuesDisponibles = session->LocateViews(espace, instant, vues);
        auto& controle = personas[actif];
        const auto& entree = NkEvents().GetInputState();
        const float secondes = NkMin(float(cadence.Reset().ToSeconds()), 0.05f);
        if (!ui.pause) {
            const float cibleAngle = visite.fauteuilIncline ? 0.f : 25.f;
            angleFauteuil +=
                NkClamp(cibleAngle - angleFauteuil, -secondes * 20.f, secondes * 20.f);
        }
        const float ancienYaw = controle.yaw;
        const float ancienPitch = controle.pitch;
        bool teteEnMouvement = false;
        if (!ui.pause && !automatique) {
            teteEnMouvement = Orientation(controle, entree.GetKeyboard(), souris, secondes);
            Deplacement(cabinet, entree.GetKeyboard(), controle.pose, secondes);
        }
        if (options.capture) {
            controle.pose = PointDeVue(cabinet, visite.etape);
        }
        const auto& pose = controle.pose;
        sons.Ecouter(pose);
        if (options.essai && audio && images % 5 == 0) {
            sonObjet((images / 5) % NombreMeubles);
        }

        if (objetTenu != AucunObjet && !ui.pause) {
            auto& objet = cabinet.objets[objetTenu];
            const auto avant = objet;
            saisie.Deplacer(cabinet.objets, NombreMeubles, pose);
            objet.centre.y = avant.centre.y;
            objet.centre.x = NkClamp(objet.centre.x, objet.demiDimensions.x,
                                     cabinet.largeur - objet.demiDimensions.x);
            objet.centre.z =
                NkClamp(objet.centre.z, -cabinet.profondeur + objet.demiDimensions.z,
                        -objet.demiDimensions.z);
            const auto proche = pose.position - objet.centre;
            if (!PositionLibre(cabinet, objet, objetTenu) ||
                (NkAbs(proche.x) < objet.demiDimensions.x + 0.18f &&
                 NkAbs(proche.z) < objet.demiDimensions.z + 0.18f)) {
                objet = avant;
            }
        }

        const int cible = ObjetVise(cabinet.objets, NombreMeubles, pose, 2.6f);
        if (action) {
            if (objetTenu != AucunObjet) {
                sonObjet(objetTenu);
                saisie.Poser();
                objetTenu = AucunObjet;
            } else if (saisie.Prendre(cabinet.objets, NombreMeubles, cible, pose)) {
                objetTenu = cible;
            }
        }
        if (ecouter) {
            const int instrument =
                cible == AucunObjet ? EtapeVisite(visite.etape).instrument : cible;
            if (instrument != AucunObjet) {
                sonObjet(instrument);
            }
        }
        if (sauvegarder) {
            message = SauverVisite(cabinet, visite, "ma-visite.vr06")
                          ? "Visite sauvegardée."
                          : "Impossible d’écrire ma-visite.vr06.";
        }
        if (charger) {
            saisie.Poser();
            objetTenu = AucunObjet;
            const bool fait = ChargerVisite(cabinet, visite, "ma-visite.vr06");
            sons.Volume(visite.volume);
            message =
                fait ? "Disposition et étape restaurées." : "Sauvegarde absente ou invalide.";
        }

        const auto direction = NkXrForward(pose.orientation);
        ui.visePanneau = !ui.pause && RegardePanneau(pose);
        const int explique = regard.Actualiser(cible, direction, NkXrSession::Now(),
                                               ui.pause || teteEnMouvement);
        const char* texte = message.CStr();
        if (aide) {
            texte = "O panneau · F2 mono/stéréo · Tab parent/enfant · F5 sauver · F9 relire";
        } else if (ui.visePanneau) {
            texte = "Appuie sur E pour ouvrir les commandes du cabinet.";
        } else if (objetTenu != AucunObjet) {
            texte = "Objet saisi. Déplace-toi et appuie sur Espace pour poser.";
        } else if (explique != AucunObjet) {
            texte = cabinet.meubles[explique].explication;
        } else if (!audio) {
            texte = "Son indisponible · branche une sortie audio pour écouter les instruments.";
        }

        NkChrono chronoRendu;
        NkXrPose affichagePose = pose;
        if (prediction && teteEnMouvement && secondes > 0.001f) {
            const float avance =
                NkClamp(float(double(instant - NkXrSession::Now()) * 1e-9), 0.f, 0.022f);
            const float ratio = NkMin(avance / secondes, 1.f);
            affichagePose.orientation = OrientationDroite(
                controle.yaw + (controle.yaw - ancienYaw) * ratio,
                NkClamp(controle.pitch + (controle.pitch - ancienPitch) * ratio, -0.93f,
                        0.93f));
        }
        const bool dessine =
            vuesDisponibles &&
            affichage.Image(cabinet, visite, affichagePose, personas[1 - actif].pose, vues,
                            texte, cible, ui, angleFauteuil, !options.mesures || mode != 0);
        if (options.mesures) {
            rendu.GetDevice()->WaitIdle();
        }
        const auto ms = chronoRendu.Elapsed().ToMilliseconds();

        NkXrFrameEndInfo fin;
        fin.displayTime = trame.predictedDisplayTime;
        if (!session->EndFrame(fin) || (!dessine && automatique)) {
            reussi = false;
            break;
        }
        if (!dessine) {
            NkChrono::SleepMilliseconds(12);
            continue;
        }
        if (images == 0) {
            fenetre.SetTitle("VR-06 | Cabinet fictif | Visite guidée");
        }
        if (options.essai && (images == 0 || images == ModeEssai / 2)) {
            fprintf(stderr, "%s %ux%u : %u appels de rendu\n", ui.stereo ? "Stéréo" : "Mono",
                    rendu.GetWidth(), rendu.GetHeight(), rendu.GetStats().drawCalls);
            fflush(stderr);
        }
        if (options.capture && images % 4 == 3) {
            const auto fichier = NkString::Format("etape-%d.png", visite.etape + 1);
            reussi &= affichage.Capturer(fichier.CStr());
        }
        if (options.mesures && images % ParMode >= Chauffe) {
            total += ms;
            minimum = NkMin(minimum, ms);
            maximum = NkMax(maximum, ms);
            if ((images + 1) % ParMode == 0 && chiffres) {
                fprintf(chiffres, "%s,%d,%d,%d,%.4f,%.4f,%.4f\n", ui.stereo ? "stereo" : "mono",
                        prediction, mode != 0, ParMode - Chauffe, total / (ParMode - Chauffe),
                        minimum, maximum);
                fflush(chiffres);
                minimum = 1e9;
                maximum = total = 0.0;
            }
        }
        ++images;
        if ((options.essai && images >= ModeEssai) ||
            (options.mesures && images >= ParMode * 4) ||
            (options.capture && images >= NombreEtapes * 4)) {
            break;
        }
    }
    if (chiffres) {
        fclose(chiffres);
    }
    session->RequestExit();
    session->End();
    NkXrSession::Destroy(session);
    if (options.essai) {
        const bool commandes =
            ui.panneau && !visite.fauteuilIncline && visite.lampeAllumee && !ui.pause;
        const bool redimensionne = rendu.GetWidth() == 1000 && rendu.GetHeight() == 610;
        fprintf(stderr, "Clics du panneau : %s. Redimensionnement %ux%u : %s.\n",
                commandes ? "OK" : "ECHEC", rendu.GetWidth(), rendu.GetHeight(),
                redimensionne ? "OK" : "ECHEC");
        reussi &= commandes && redimensionne;
    }
    return reussi && (!options.mesures || (chiffres && images == ParMode * 4)) &&
           (!options.essai || images == ModeEssai) &&
           (!options.capture || images == NombreEtapes * 4);
}

} // namespace

int nkmain(const nkentseu::NkEntryState& etat) {
    Options options;
    NkFile fichier("rendu.ini");
    if (fichier.IsOpen() && fichier.ReadAll().Find("opengl") != NkString::npos) {
        options.api = NkGraphicsApi::NK_GFX_API_OPENGL;
    }
    for (const auto& argument : etat.UserArgs()) {
        if (argument == "--essai") {
            options.essai = true;
        }
        if (argument == "--opengl") {
            options.api = NkGraphicsApi::NK_GFX_API_OPENGL;
        }
        if (argument == "--dx11") {
            options.api = NkGraphicsApi::NK_GFX_API_DX11;
        }
        if (argument == "--mono") {
            options.stereo = false;
        }
        if (argument == "--stereo") {
            options.stereo = true;
        }
        if (argument == "--mesures") {
            options.mesures = true;
        }
        if (argument == "--captures") {
            options.capture = true;
        }
    }
    Cabinet cabinet{};
    if (!cabinet.Charger("assets/cabinet-fictif")) {
        fputs("Plan ou modèles introuvables. Lancer depuis le dossier du projet.\n", stderr);
        return 2;
    }

    NkWindowConfig fenetreConfig;
    fenetreConfig.title = "VR-06 | Cabinet fictif | Chargement de la visite...";
    fenetreConfig.width = 1120;
    fenetreConfig.height = 680;
    fenetreConfig.resizable = true;
    fenetreConfig.minWidth = 880;
    fenetreConfig.minHeight = 550;
    NkWindow fenetre;
    if (!fenetre.Create(fenetreConfig)) {
        return 3;
    }

    NkDeviceInitInfo appareil;
    appareil.api = options.api;
    appareil.surface = fenetre.GetSurfaceDesc();
    appareil.width = fenetreConfig.width;
    appareil.height = fenetreConfig.height;
    NkIDevice* device = NkDeviceFactory::Create(appareil);
    if (!device) {
        return 4;
    }
    auto cfg = NkRendererConfig::ForMinimal(appareil.api, appareil.width, appareil.height);
    cfg.subsystems = NK_SS_RENDER3D | NK_SS_RENDER2D | NK_SS_TEXT | NK_SS_OFFSCREEN;
    cfg.pipeline = NkPipelineMode::NK_FORWARD;
    cfg.hdr = true;
    cfg.shadow.enabled = false;
    cfg.vsync = !options.mesures;
    auto* rendu = NkRenderer::Create(device, cfg);
    const bool initialise = rendu && (rendu->IsValid() || rendu->Initialize());
    if (initialise && !options.mesures) {
        rendu->SetFrameRateCap(60.f);
    }
    const bool ok = initialise && Parcourir(fenetre, *rendu, cabinet, options);
    if (rendu) {
        NkRenderer::Destroy(rendu);
    }
    NkDeviceFactory::Destroy(device);
    return ok ? 0 : 5;
}
