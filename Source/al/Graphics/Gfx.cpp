#include "al/Graphics/Gfx.h"

#include <cstdint>

namespace al {

// Framebuffer storage for top and bottom screens
// Top: 800x240 (wide mode), Bottom: 320x240
static u8* sTopFramebuffer = nullptr;
static u8* sBottomFramebuffer = nullptr;

// 3DS GPU (PICARD) register base address
static volatile u32* sGpuRegs = (volatile u32*)0x10140000;

// Framebuffer sizes
static const int sTopFbSize = SCREEN_TOP_WIDTH * SCREEN_TOP_HEIGHT * 4;  // RGBA8
static const int sBottomFbSize = SCREEN_BOTTOM_WIDTH * SCREEN_BOTTOM_HEIGHT * 4;

// 3DS Display Controller (LCDC) register offsets
// These configure the hardware display output for the top screen
static const int REG_DISP_TOP_FRAMEBASE = 0x000 / 4;   // Framebuffer base address
static const int REG_DISP_TOP_FRAMESIZE = 0x004 / 4;   // Framebuffer size (width|height)
static const int REG_DISP_TOP_FORMAT    = 0x008 / 4;   // Pixel format
static const int REG_DISP_TOP_ENABLE    = 0x00C / 4;   // Display enable

void gfxInit()
{
    // Allocate framebuffer memory
    sTopFramebuffer = new u8[sTopFbSize]();
    sBottomFramebuffer = new u8[sBottomFbSize]();

    // Configure 3DS GPU (PICARD) for 800px wide top screen
    // Set framebuffer base address for top screen
    sGpuRegs[REG_DISP_TOP_FRAMEBASE] = static_cast<u32>(reinterpret_cast<uintptr_t>(sTopFramebuffer));

    // Set framebuffer size: width in lower 16 bits, height in upper 16 bits
    sGpuRegs[REG_DISP_TOP_FRAMESIZE] = (SCREEN_TOP_HEIGHT << 16) | SCREEN_TOP_WIDTH;

    // Set pixel format: RGBA8888
    sGpuRegs[REG_DISP_TOP_FORMAT] = FRAMEBUFFER_FORMAT_RGBA8;

    // Enable top screen display
    sGpuRegs[REG_DISP_TOP_ENABLE] = 0x01;
}

void gfxSwapBuffers()
{
    // Wait for VBlank and swap framebuffers
    // Real implementation would poll GSP status register
    // and flip between front/back framebuffers
}

void gfxFlushBuffers()
{
    // Flush GPU command buffer to ensure all drawing commands complete
    // Real implementation would write to GSP command FIFO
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
