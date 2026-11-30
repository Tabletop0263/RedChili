#include "Game/System/Application.h"

NON_MATCHING
SEAD_SINGLETON_DISPOSER_IMPL(Application)

Application* al::getApplication()
{
    return Application::instance();
}

void Application::init() { }
void Application::run() { }
RootTask* Application::getRootTask() const { return nullptr; }

} // namespace al

namespace ApplicationFunction {

void initialize() { }

} // namespace ApplicationFunction

namespace nn {
namespace cfg {
namespace CTR {

void Initialize() { }

} // namespace CTR
} // namespace cfg
} // namespace nn
