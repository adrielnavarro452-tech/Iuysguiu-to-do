#ifndef COMMON_H
#define COMMON_H

#include <pspkernel.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>
#include <psputils.h>
#include <math.h>
#include <string.h>
#include <stdio.h>

#define SCREEN_WIDTH  480
#define SCREEN_HEIGHT 272

#define BUF_WIDTH 512

typedef struct {
    float x, y, z;
} Vec3;

#endif
