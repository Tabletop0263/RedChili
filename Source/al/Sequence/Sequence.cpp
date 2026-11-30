#include "al/Sequence/Sequence.h"

namespace al {

void Sequence::init() { }
void Sequence::unk1()
{
    if (mCurrentScene)
        mCurrentScene->drawMainTop();
}
void Sequence::unk2()
{
    if (mCurrentScene)
        mCurrentScene->drawSubTop();
}
void Sequence::unk3()
{
    if (mCurrentScene)
        mCurrentScene->drawMainBottom();
}
bool Sequence::isDisposable() const { return true; }
bool Sequence::unk4() { return false; }
int Sequence::unk5() { return unk6() ^ 1; }

Sequence::Sequence(const char* name) : NerveExecutor(name) { }
void Sequence::update() { }
int Sequence::unk6() { return 0; }

} // namespace al
