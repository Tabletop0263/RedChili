#include "al/Graphics/Gfx.h"

namespace al {

// Framebuffer storage for top and bottom screens
// Top: 800x240 (wide mode), Bottom: 320x240
static u8* sTopFramebuffer = nullptr;
static u8* sBottomFramebuffer = nullptr;

// 3DS GPU register base address
static volatile u32* sGpuRegs = (volatile u32*)0x10140000;

// Framebuffer sizes
static const int sTopFbSize = SCREEN_TOP_WIDTH * SCREEN_TOP_HEIGHT * 4;  // RGBA8
static const int sBottomFbSize = SCREEN_BOTTOM_WIDTH * SCREEN_BOTTOM_HEIGHT * 4;

void gfxInit()
{
    // Safe-default stub: allocate framebuffer storage
    // Real implementation would configure GSP GPU registers,
    // set up framebuffer memory, and enable display
    sTopFramebuffer = new u8[sTopFbSize]();
    sBottomFramebuffer = new u8[sBottomFbSize]();
}

void gfxSwapBuffers()
{
    // Safe-default stub: real implementation would swap framebuffers
    // and wait for VBlank via GSP GPU
}

void gfxFlushBuffers()
{
    // Safe-default stub: real implementation would flush GPU command buffer
}

void* getTopFramebuffer()
{
    return sTopFramebuffer;
}

void* getBottomFramebuffer()
{
    return sBottomFramebuffer;
}

int getScreenWidth(bool topScreen)
{
    return topScreen ? SCREEN_TOP_WIDTH : SCREEN_BOTTOM_WIDTH;
}

int getScreenHeight(bool topScreen)
{
    return topScreen ? SCREEN_TOP_HEIGHT : SCREEN_BOTTOM_HEIGHT;
}

} // namespace al
