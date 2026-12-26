#ifndef PLAYER_H
#define PLAYER_H

#include "common.h"

typedef struct {
    Vec3  pos;
    float yaw;
    float pitch;
    float height;       // current eye height
    int   crouching;
    int   holding;      // simple pick-up flag (0 = empty hands)
} Player;

void player_init(Player* p);
void player_update(Player* p, SceCtrlData* pad, float dt);
void player_crouch_toggle(Player* p);

#endif
