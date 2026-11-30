#include "al/Execute/ExecuteTableHolderDraw.h"
#include "al/Execute/ExecuteOrder.h"
#include "al/Functor/FunctorBase.h"

namespace al {

ExecuteTableHolderDraw::ExecuteTableHolderDraw()
    : _0(0)
    , _4(0)
    , _8(0)
    , _C(0)
    , _10(0)
    , _14(0)
    , _18(0)
    , _1C(0)
    , _20(0)
    , _24(0)
    , _28(0)
    , _2C(0)
    , _30(0)
    , _34(0)
    , _38(0)
    , _3C(0)
    , _40(0)
    , _44(0)
    , _48(0)
    , _4C(0)
{
}

void ExecuteTableHolderDraw::init(const char*, const ExecuteOrder*, int) { }
void ExecuteTableHolderDraw::createExecutorListTable() { }
void ExecuteTableHolderDraw::tryRegisterUser(IUseExecutor*, const char*) { }
void ExecuteTableHolderDraw::tryRegisterFunctor(const FunctorBase&, const char*) { }

} // namespace al
