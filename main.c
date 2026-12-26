/*
 * Hello Neighbor PSP - Prototype
 * Basic first-person controller with crouch + pick-up
 *
 * This is a starting skeleton only.
 * It does NOT contain the full game, levels, AI, or rendering.
 *
 * Requires PSPSDK to compile.
 */

#include "common.h"
#include "player.h"

PSP_MODULE_INFO("HelloNeighborPSP", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(2048);

static unsigned int __attribute__((aligned(16))) list[262144];

Player player;

static int exit_cb(int a, int b, void* c) { sceKernelExitGame(); return 0; }
static int cb_thread(SceSize args, void* argp) {
    int id = sceKernelCreateCallback("exit", exit_cb, NULL);
    sceKernelRegisterExitCallback(id);
    sceKernelSleepThreadCB();
    return 0;
}

int main(int argc, char* argv[]) {
    int th = sceKernelCreateThread("callbacks", cb_thread, 0x11, 0x1000, 0, 0);
    if (th >= 0) sceKernelStartThread(th, 0, 0);

    // Initialize GU (very basic)
    void* fbp0 = (void*)0;   // VRAM offset
    void* fbp1 = (void*)(512*272*4);
    void* zbp  = (void*)(512*272*8);

    sceGuInit();
    sceGuStart(GU_DIRECT, list);

    sceGuDrawBuffer(GU_PSM_8888, fbp0, BUF_WIDTH);
    sceGuDispBuffer(SCREEN_WIDTH, SCREEN_HEIGHT, fbp1, BUF_WIDTH);
    sceGuDepthBuffer(zbp, BUF_WIDTH);

    sceGuOffset(2048 - (SCREEN_WIDTH/2), 2048 - (SCREEN_HEIGHT/2));
    sceGuViewport(2048, 2048, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDepthFunc(GU_GEQUAL);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuFrontFace(GU_CW);
    sceGuShadeModel(GU_SMOOTH);
    sceGuEnable(GU_CULL_FACE);
    sceGuEnable(GU_CLIP_PLANES);
    sceGuFinish();
    sceGuSync(0, 0);

    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);

    // Init player
    player_init(&player);

    // Input
    SceCtrlData pad;
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    // Simple game loop
    while (1) {
        sceCtrlReadBufferPositive(&pad, 1);

        // Rough fixed timestep
        float dt = 1.0f / 60.0f;

        player_update(&player, &pad, dt);

        // Start frame
        sceGuStart(GU_DIRECT, list);
        sceGuClearColor(0xFF202030);   // dark blue-ish background
        sceGuClearDepth(0);
        sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

        // Camera setup (very basic)
        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumPerspective(75.0f, 16.0f/9.0f, 0.5f, 1000.0f);

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();

        // Apply player look
        ScePspFVector3 eye = { player.pos.x, player.pos.y, player.pos.z };
        // Simple look-at using yaw/pitch would go here
        // For prototype we just clear the screen

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        // TODO: Draw world geometry here
        // TODO: Draw first-person hands here (using your FBX after conversion)

        // Debug text could be drawn with pspDebugScreen if desired

        sceGuFinish();
        sceGuSync(0, 0);

        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();

        // Exit on Start
        if (pad.Buttons & PSP_CTRL_START) {
            break;
        }
    }

    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
