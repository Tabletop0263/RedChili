#include <nn/svc/svc_Api.h>
#include <new>
#include <sead/heap/seadHeap.h>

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
