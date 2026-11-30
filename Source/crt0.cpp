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

void* operator new(size_t size, const std::nothrow_t&) { return nullptr; }
void* operator new[](size_t size, const std::nothrow_t&) { return nullptr; }
void* operator new[](size_t size, sead::Heap* heap, int align) throw() { return nullptr; }
void operator delete(void* ptr) {}

__attribute__((weak)) void __cxa_pure_virtual() {}

sead::IDisposer::~IDisposer() { }
sead::IDisposer::IDisposer(sead::Heap* heap, sead::IDisposer::HeapNullOption option) { }

namespace nn {
namespace srv {
namespace detail {

nn::Result Service::GetServiceHandle(Handle* out, const char* service, s32, u32) { return nn::Result(); }

} // namespace detail
} // namespace srv
} // namespace nn

extern "C" bool LMSi_MemCmp(const void* a, const void* b, int size) { return false; }
extern "C" bool LMSi_AnalyzeMessageBinary(const void* data, int size) { return false; }

// Stub: original behavior unknown
static void crt0UnkFunc() { }

namespace nn {
namespace ndm {

void SuspendScheduler(bool) { }

} // namespace ndm
} // namespace nn

template <>
s32 sead::BufferedSafeStringBase<char>::format(const char*, ...) { return 0; }

template <>
s32 sead::BufferedSafeStringBase<char>::formatV(const char*, va_list) { return 0; }

template <>
s32 sead::BufferedSafeStringBase<char16>::format(const char16*, ...) { return 0; }

template <>
s32 sead::BufferedSafeStringBase<char16>::formatV(const char16*, va_list) { return 0; }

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
