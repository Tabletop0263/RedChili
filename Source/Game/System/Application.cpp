#include "Game/System/Application.h"

SEAD_SINGLETON_DISPOSER_IMPL(Application)

namespace al {

Application* getApplication()
{
    return Application::instance();
}

} // namespace al

void Application::init() { }
void Application::run() { }
RootTask* Application::getRootTask() const { return nullptr; }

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
