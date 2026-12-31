// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x260];
    /* 0x264 */ Vec3 unk_0x264[4];
    /* 0x294 */ void* unk_0x294[4];
} UnkActor;

extern u8 lbl_804A39DC[]; /* vtable */

void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);
