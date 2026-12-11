#include "NKXR/NKXR.h"

#include <stdio.h>

namespace {

using namespace nkentseu;
using namespace nkentseu::xr;

bool VerifierEcart(float ecartAttendu) {
    NkXrSessionDesc config;
    config.ipdMeters = ecartAttendu;
    config.simulator.poseFixed = true;
    config.simulator.position = {1.0f, 1.2f, -1.0f};

    NkXrSession* session = NkXrSession::Create(config);
    if (!session) {
        fputs("Impossible de creer la session NKXR.\n", stderr);
        return false;
    }

    bool reussi = false;
    if (session->Begin()) {
        NkXrFrameState trame;
        if (session->WaitFrame(trame) && session->BeginFrame()) {
            NkXrView vues[NK_XR_EYE_COUNT]{};
            const NkXrSpace scene(NkXrSpaceType::NK_XR_SPACE_STAGE);
            const bool localisees = session->LocateViews(scene, trame.predictedDisplayTime, vues);
            NkXrFrameEndInfo fin;
            fin.displayTime = trame.predictedDisplayTime;
            const bool trameFermee = session->EndFrame(fin);
            if (localisees && trameFermee) {
                const float ecartObserve = (vues[1].position - vues[0].position).Len();
                const float erreur = ecartObserve - ecartAttendu;
                const bool gaucheADroite = vues[0].position.x < vues[1].position.x;
                reussi = gaucheADroite && erreur > -0.0001f && erreur < 0.0001f;
                printf("%.0f mm demandes, %.2f mm observes, %s\n",
                       1000.0f * ecartAttendu, 1000.0f * ecartObserve,
                       reussi ? "OK" : "verification echouee");
            }
        }
        session->RequestExit();
        session->End();
    }
    NkXrSession::Destroy(session);
    return reussi;
}

}  // namespace

int main() {
    const bool ecart60 = VerifierEcart(0.060f);
    const bool ecart68 = VerifierEcart(0.068f);
    return ecart60 && ecart68 ? 0 : 1;
}
