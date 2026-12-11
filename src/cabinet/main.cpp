#include "../piece/cabinet.h"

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

bool Chevauche(const Objet& premier, const Objet& second) {
    return NkAbs(premier.centre.x - second.centre.x) <
               premier.demiDimensions.x + second.demiDimensions.x &&
           NkAbs(premier.centre.z - second.centre.z) <
               premier.demiDimensions.z + second.demiDimensions.z;
}

bool PositionLibre(const Cabinet& cabinet, const Objet& volume, int ignore = AucunObjet) {
    for (int index = 0; index < NombreMeubles; ++index) {
        if (index != ignore && Chevauche(volume, cabinet.objets[index])) {
            return false;
        }
    }
    return true;
}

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
    bool stereo = false;
    NkGraphicsApi api = NkGraphicsApi::NK_GFX_API_DX11;
};

class Affichage {
public:
    explicit Affichage(NkRenderer& moteur) : moteur_(moteur) {}
    ~Affichage() {
        for (auto*& oeil : yeux_) {
            if (oeil) {
                moteur_.DestroyOffscreen(oeil);
            }
        }
    }

    bool Ouvrir() {
        if (!formes_.Initialiser(moteur_)) {
            return false;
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
        auto* texte = moteur_.GetTextRenderer();
        font_ = texte->LoadFont("C:/Windows/Fonts/segoeui.ttf", 23.f);
        if (!font_.IsValid()) {
            font_ = texte->GetDefaultFont();
        }
        return font_.IsValid();
    }

    bool Image(const Cabinet& cabinet, const NkXrPose& pose, const NkXrView* vues, bool stereo,
               const char* indication, bool vise) {
        const uint32 largeur = moteur_.GetWidth();
        const uint32 hauteur = moteur_.GetHeight();
        if (yeux_[0]->GetWidth() != largeur / 2 || yeux_[0]->GetHeight() != hauteur) {
            moteur_.GetDevice()->WaitIdle();
            for (auto* oeil : yeux_) {
                if (!oeil->Resize(largeur / 2, hauteur)) {
                    return false;
                }
            }
        }
        if (!moteur_.BeginFrame()) {
            return false;
        }
        auto* cmd = moteur_.GetCmd();
        const auto centre = (vues[0].position + vues[1].position) * 0.5f;
        const auto inverseSuivi = vues[0].orientation.Conjugate();

        if (stereo) {
            for (int numero = 0; numero < 2; ++numero) {
                auto& cible = *yeux_[numero];
                const auto decalage = inverseSuivi * (vues[numero].position - centre);
                const auto position = pose.position + pose.orientation * decalage;
                const auto& fov = vues[numero].fov;
                auto scene = Scene(cabinet, position, pose.orientation, cible.GetWidth(),
                                   cible.GetHeight());
                scene.camera.SetFovAsym(fov.angleLeft, fov.angleRight, fov.angleUp,
                                        fov.angleDown);
                Dessiner(cabinet, scene, &cible);
            }
        } else {
            auto scene = Scene(cabinet, pose.position, pose.orientation, largeur, hauteur);
            Dessiner(cabinet, scene, nullptr);
        }

        auto* dessin = moteur_.GetRender2D();
        auto* texte = moteur_.GetTextRenderer();
        // Les sprites et le HUD sont déjà exprimés en pixels depuis le coin supérieur gauche.
        cmd->SetViewport({0.f, 0.f, float(largeur), float(hauteur)});
        cmd->SetScissor({0, 0, int(largeur), int(hauteur)});
        dessin->Begin(cmd, largeur, hauteur);
        if (stereo) {
            const bool inverse = NkOffscreenStoredIsBottomUp(moteur_.GetConfig().api);
            const NkRectF uv = inverse ? NkRectF{0, 1, 1, -1} : NkRectF{0, 0, 1, 1};
            const NkVec4f filtre{1.f, 1.f, 1.f, 1.f};
            dessin->DrawSprite({0, 0, largeur * 0.5f, float(hauteur)},
                               yeux_[0]->GetColorResult(), filtre, uv);
            dessin->DrawSprite({largeur * 0.5f, 0, largeur * 0.5f, float(hauteur)},
                               yeux_[1]->GetColorResult(), filtre, uv);
            dessin->FillRect({largeur * 0.5f - 1.f, 0, 2, float(hauteur)},
                             {0.04f, 0.10f, 0.10f, 1.f});
        }

        const float w = float(largeur);
        const float h = float(hauteur);
        const NkVec4f couleur =
            vise ? NkVec4f{1.f, 0.71f, 0.30f, 1.f} : NkVec4f{1.f, 1.f, 1.f, 0.85f};
        dessin->DrawCircle({stereo ? w * 0.25f : w * 0.5f, h * 0.5f}, 6.f, couleur, 2.f, 16);
        if (stereo) {
            dessin->DrawCircle({w * 0.75f, h * 0.5f}, 6.f, couleur, 2.f, 16);
        }
        dessin->FillRect({0.f, h - 48.f, w, 48.f}, {0.04f, 0.12f, 0.13f, 0.93f});
        texte->DrawTextCentered({0.f, h - 48.f, w, 48.f}, indication, font_, 17.f, 0xFFFFFFFF);
        dessin->End();
        moteur_.Present();
        moteur_.EndFrame();
        return true;
    }

private:
    NkSceneContext Scene(const Cabinet& cabinet, NkVec3f position, NkQuatf rotation,
                         uint32 largeur, uint32 hauteur) const {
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
        return scene;
    }

    void Dessiner(const Cabinet& cabinet, const NkSceneContext& scene,
                  NkOffscreenTarget* cible) {
        auto& troisD = *moteur_.GetRender3D();
        auto* cmd = moteur_.GetCmd();
        if (cible) {
            cible->BeginCapture(cmd, true, {0.07f, 0.10f, 0.12f, 1.f}, true);
            troisD.OnResize(cible->GetWidth(), cible->GetHeight());
        }
        troisD.BeginScene(scene);
        for (const auto& forme : cabinet.salle) {
            formes_.Dessiner(troisD, forme);
        }

        for (int index = 0; index < NombreMeubles; ++index) {
            const auto origine =
                cabinet.objets[index].centre - cabinet.meubles[index].centreLocal;
            const auto& parties = cabinet.meubles[index].formes;
            for (usize partie = 0; partie < parties.Size(); ++partie) {
                formes_.Dessiner(troisD, parties[partie], origine);
            }
        }

        if (cible) {
            troisD.Flush(cmd, cible->GetRP());
            cible->EndCapture(cmd);
            troisD.OnResize(moteur_.GetWidth(), moteur_.GetHeight());
        }
    }

    NkRenderer& moteur_;
    RenduCabinet formes_;
    NkOffscreenTarget* yeux_[2]{};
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

bool Parcourir(NkWindow& fenetre, NkRenderer& rendu, Cabinet& cabinet, const Options& options) {
    Affichage affichage(rendu);
    if (!affichage.Ouvrir()) {
        return false;
    }

    NkXrSessionDesc desc;
    desc.window = &fenetre;
    desc.simulator.eyeHeightMeters = 1.18f;
    desc.simulator.poseFixed = true;
    auto* session = NkXrSession::Create(desc);
    if (!session) {
        return false;
    }
    if (!session->Begin()) {
        NkXrSession::Destroy(session);
        return false;
    }

    const NkXrSpace espace(NkXrSpaceType::NK_XR_SPACE_STAGE);
    Controle controle{{{0.82f, 1.18f, -0.39f}, {}}, -0.65f, -0.11f};
    controle.pose.orientation = OrientationDroite(controle.yaw, controle.pitch);
    NkChrono cadence;
    constexpr int Chauffe = 24;
    constexpr int Echantillon = 60;
    constexpr int ImagesEssai = 32;
    const bool automatique = options.essai || options.mesures;
    bool stereo = options.stereo || options.mesures;
    bool ouvert = true;
    bool valide = true;
    int images = 0;
    double total = 0.0;
    double minimum = 1e9;
    double maximum = 0.0;
    FILE* csv = options.mesures ? fopen("MESURES.csv", "w") : nullptr;
    Saisie saisie;
    int objetTenu = AucunObjet;
    while (fenetre.IsOpen() && ouvert) {
        NkVec2f souris{};
        bool action = false;
        while (auto* evenement = NkEvents().PollEvent()) {
            ouvert &= evenement->GetType() != NkEventType::NK_WINDOW_CLOSE;
            if (automatique) {
                continue;
            }
            if (const auto* mouvement = evenement->As<NkMouseMoveEvent>()) {
                if (mouvement->GetButtons().IsDown(NkMouseButton::NK_MB_RIGHT)) {
                    souris.x += float(mouvement->GetDeltaX());
                    souris.y += float(mouvement->GetDeltaY());
                }
            }
            if (const auto* touche = evenement->As<NkKeyPressEvent>()) {
                ouvert &= touche->GetKey() != NkKey::NK_ESCAPE;
                if (touche->GetKey() == NkKey::NK_F2) {
                    stereo = !stereo;
                }
                action |= touche->GetKey() == NkKey::NK_SPACE;
            }
        }
        if (!ouvert) {
            break;
        }
        const auto taille = fenetre.GetSize();
        if (fenetre.IsMinimized() || taille.x < 1 || taille.y < 1) {
            NkChrono::SleepMilliseconds(35);
            continue;
        }
        if (rendu.GetWidth() != taille.x || rendu.GetHeight() != taille.y) {
            rendu.OnResize(taille.x, taille.y);
        }
        if (options.essai) {
            stereo = images >= ImagesEssai / 2;
        }

        const auto& clavier = NkEvents().GetInputState().GetKeyboard();
        const float secondes = NkMin(float(cadence.Reset().ToSeconds()), 0.05f);
        if (!automatique) {
            Orientation(controle, clavier, souris, secondes);
            Deplacement(cabinet, clavier, controle.pose, secondes);
        }
        const auto& pose = controle.pose;
        if (objetTenu != AucunObjet) {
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
                saisie.Poser();
                objetTenu = AucunObjet;
            } else if (saisie.Prendre(cabinet.objets, NombreMeubles, cible, pose)) {
                objetTenu = cible;
            }
        }
        const bool vise = cible != AucunObjet;
        const char* indication =
            objetTenu != AucunObjet
                ? "Objet saisi · Espace pour poser"
                : "Flèches pour se déplacer · Vise un objet, puis Espace · F2 stéréo";
        NkXrFrameState trame;
        if (!session->WaitFrame(trame) || !session->BeginFrame()) {
            valide = false;
            break;
        }
        NkXrView vues[NK_XR_EYE_COUNT]{};
        const bool localise = session->LocateViews(espace, trame.predictedDisplayTime, vues);
        NkChrono chrono;
        const bool dessine =
            localise && affichage.Image(cabinet, pose, vues, stereo, indication, vise);
        if (options.mesures) {
            rendu.GetDevice()->WaitIdle();
        }
        const auto ms = chrono.Elapsed().ToMilliseconds();
        NkXrFrameEndInfo fin;
        fin.displayTime = trame.predictedDisplayTime;
        if (!session->EndFrame(fin) || (!dessine && automatique)) {
            valide = false;
            break;
        }
        if (!dessine) {
            continue;
        }

        if (options.essai && (images == 0 || images == ImagesEssai / 2)) {
            fprintf(stderr, "%s %ux%u : %u appels de rendu\n", stereo ? "Stéréo" : "Mono",
                    rendu.GetWidth(), rendu.GetHeight(), rendu.GetStats().drawCalls);
        }
        if (options.mesures && images >= Chauffe) {
            total += ms;
            minimum = NkMin(minimum, ms);
            maximum = NkMax(maximum, ms);
        }
        ++images;
        if ((options.essai && images == ImagesEssai) ||
            (options.mesures && images == Chauffe + Echantillon)) {
            break;
        }
    }
    if (csv) {
        if (images == Chauffe + Echantillon) {
            fprintf(csv, "mode,images,moyenne_ms,min_ms,max_ms\nstereo,%d,%.4f,%.4f,%.4f\n",
                    Echantillon, total / Echantillon, minimum, maximum);
        }
        fclose(csv);
    }
    session->RequestExit();
    session->End();
    NkXrSession::Destroy(session);
    return valide && (!options.essai || images == ImagesEssai) &&
           (!options.mesures || (csv && images == Chauffe + Echantillon));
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
    }
    Cabinet cabinet{};
    if (!cabinet.Charger("assets/cabinet-fictif")) {
        fputs("Plan ou modèles introuvables. Lancer depuis le dossier du projet.\n", stderr);
        return 2;
    }

    NkWindowConfig fenetreConfig;
    fenetreConfig.title = "VR-06 | Cabinet fictif | Chargement de la pièce...";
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
