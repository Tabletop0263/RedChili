#include <nn/svc/svc_Api.h>
#include <new>
#include <sead/heap/seadHeap.h>
#include <sead/heap/seadDisposer.h>
#include <nn/srv/detail/srv_Service.h>
#include <sead/prim/seadSafeString.h>
#include <cstdarg>
#include "armcc_compat.h"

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

// ARMCC __asm entry point -- GCC-compatible replacement
// On ARMCC this was the actual __ctr_start entry point with inline assembly.
// For GCC/host builds, this calls the same init sequence as a regular function.
extern "C" void __ctr_start()
{
    nninitRegion();
    nninitLocale();
    nninitSystem();
    nninitStartUp();
    // __cpp_initialize_aeabi_ is being nopped
    nninitCallStaticInitializers();
    nninitSetup();
    nnMain();
    nn::svc::ExitProcess();
}
