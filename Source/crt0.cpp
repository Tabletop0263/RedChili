#include <nn/svc/svc_Api.h>
#include <new>
#include <sead/heap/seadHeap.h>
#include <sead/heap/seadDisposer.h>
#include <nn/srv/detail/srv_Service.h>
#include <sead/prim/seadSafeString.h>
#include <cstdarg>

extern "C" void nninitRegion()
{
}
extern "C" void nninitLocale()
{
}
extern "C" void nninitSystem()
{
}
extern "C" void nninitStartUp()
{
}
extern "C" __weak void __cpp_initialize_aeabi_()
{
}
extern "C" void nninitCallStaticInitializers()
{
}
extern "C" void nninitSetup()
{
}
extern "C" void nnMain();

void* operator new(unsigned int size, const std::nothrow_t&) noexcept { return nullptr; }
void* operator new[](unsigned int size, const std::nothrow_t&) noexcept { return nullptr; }
void* operator new[](unsigned int size, sead::Heap* heap, int align) { return nullptr; }
void operator delete(void* ptr) {}

__attribute__((weak)) void __cxa_pure_virtual() {}

sead::IDisposer::~IDisposer() { }
sead::IDisposer::IDisposer(sead::Heap* heap, sead::IDisposer::HeapNullOption option) { }

namespace nn {
namespace srv {
namespace detail {

Result Service::GetServiceHandle(Handle* out, const char* service, s32, u32) { return Result(0); }

} // namespace detail
} // namespace srv
} // namespace nn

extern "C" bool LMSi_MemCmp(const void* a, const void* b, int size) { return false; }
extern "C" bool LMSi_AnalyzeMessageBinary(const void* data, int size) { return false; }

// Stub: original behavior unknown
static void crt0UnkFunc() { }

void nn::ndm::SuspendScheduler(bool) { }

template <typename T>
void sead::BufferedSafeStringBase<T>::format(const char*, ...) { }

template <typename T>
void sead::BufferedSafeStringBase<T>::formatV(const char*, std::__va_list) { }

// clang-format off
extern "C" __asm void __ctr_start()   
{
    bl __cpp(nninitRegion)
    bl __cpp(nninitLocale)
    bl __cpp(nninitSystem)
    bl __cpp(nninitStartUp)
    bl __cpp(__cpp_initialize_aeabi_) // this is being nopped
    bl __cpp(nninitCallStaticInitializers)
    bl __cpp(nninitSetup)
    bl __cpp(nnMain)
    b __cpp(nn::svc::ExitProcess)
}
// clang-format on
