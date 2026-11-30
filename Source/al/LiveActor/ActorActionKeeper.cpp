#include "al/LiveActor/ActorActionKeeper.h"

namespace al {

void ActorActionKeeper::tryStartActionNoAnim(const char* name)
{
}

void startHitReaction(const LiveActor* actor, const char* name)
{
}

#define AL_LIVEACTOR_REACTION(TYPE, NAME)               \
    void startHitReaction##TYPE(const LiveActor* actor) \
    {                                                   \
        startHitReaction(actor, NAME);                  \
    }

AL_LIVEACTOR_REACTION(Appear, "Appear")
AL_LIVEACTOR_REACTION(Disappear, "Disappear")
AL_LIVEACTOR_REACTION(PressDown, "PressDown")
AL_LIVEACTOR_REACTION(Death, "Death")
AL_LIVEACTOR_REACTION(Hit, "Hit")
AL_LIVEACTOR_REACTION(BlowHit, "BlowHit")
AL_LIVEACTOR_REACTION(Break, "Break")
AL_LIVEACTOR_REACTION(Start, "Start")
AL_LIVEACTOR_REACTION(End, "End")
AL_LIVEACTOR_REACTION(OnGround, "OnGround")
AL_LIVEACTOR_REACTION(Get, "Get")

} // namespace al
