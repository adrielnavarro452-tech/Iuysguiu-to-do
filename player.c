#include "player.h"

#define MOVE_SPEED      80.0f
#define CROUCH_SPEED    40.0f
#define STAND_HEIGHT    1.70f
#define CROUCH_HEIGHT   0.95f

void player_init(Player* p) {
    p->pos.x = 0.0f;
    p->pos.y = STAND_HEIGHT;
    p->pos.z = 5.0f;          // start a bit away from origin
    p->yaw   = 0.0f;
    p->pitch = 0.0f;
    p->height = STAND_HEIGHT;
    p->crouching = 0;
    p->holding = 0;
}

void player_crouch_toggle(Player* p) {
    p->crouching = !p->crouching;
    p->height = p->crouching ? CROUCH_HEIGHT : STAND_HEIGHT;
    p->pos.y = p->height;
}

void player_update(Player* p, SceCtrlData* pad, float dt) {
    // Look with D-Pad
    if (pad->Buttons & PSP_CTRL_LEFT)  p->yaw   -= 1.8f * dt;
    if (pad->Buttons & PSP_CTRL_RIGHT) p->yaw   += 1.8f * dt;
    if (pad->Buttons & PSP_CTRL_UP)    p->pitch += 1.2f * dt;
    if (pad->Buttons & PSP_CTRL_DOWN)  p->pitch -= 1.2f * dt;

    // Clamp pitch
    if (p->pitch >  1.4f) p->pitch =  1.4f;
    if (p->pitch < -1.4f) p->pitch = -1.4f;

    // Movement relative to yaw
    float speed = p->crouching ? CROUCH_SPEED : MOVE_SPEED;
    float forward = 0.0f;
    float strafe  = 0.0f;

    // Face buttons for movement (common PSP FPS style)
    if (pad->Buttons & PSP_CTRL_TRIANGLE) forward += 1.0f;
    if (pad->Buttons & PSP_CTRL_CROSS)    forward -= 1.0f;
    if (pad->Buttons & PSP_CTRL_SQUARE)   strafe  -= 1.0f;
    if (pad->Buttons & PSP_CTRL_CIRCLE)   strafe  += 1.0f;

    // Also support analog stick if desired
    float ax = (pad->Lx - 128) / 128.0f;
    float ay = (pad->Ly - 128) / 128.0f;
    if (fabsf(ax) > 0.2f || fabsf(ay) > 0.2f) {
        forward -= ay;
        strafe  += ax;
    }

    float rad = p->yaw;
    p->pos.x += (sinf(rad) * forward + cosf(rad) * strafe) * speed * dt;
    p->pos.z += (cosf(rad) * forward - sinf(rad) * strafe) * speed * dt;

    // Keep height consistent
    p->pos.y = p->height;

    // L Trigger = crouch toggle
    static int old_l = 0;
    int l = (pad->Buttons & PSP_CTRL_LTRIGGER) ? 1 : 0;
    if (l && !old_l) {
        player_crouch_toggle(p);
    }
    old_l = l;

    // R Trigger = pick up / drop (simple toggle for prototype)
    static int old_r = 0;
    int r = (pad->Buttons & PSP_CTRL_RTRIGGER) ? 1 : 0;
    if (r && !old_r) {
        p->holding = !p->holding;
    }
    old_r = r;
}
