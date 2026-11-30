#include "Game/Player/PlayerActionGraph.h"

void PlayerActionGraph::move()
{
    mCurrentNode->getAction()->update();
}
