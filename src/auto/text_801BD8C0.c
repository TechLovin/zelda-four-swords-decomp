// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x68];
    /* 0x68 */ Mtx mGlobalRot;
} JPABaseEmitter;

typedef struct UnkActor_801BD8C0 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3 mPos;
    /* 0x018 */ u8 unk_0x018[0x2A8 - 0x18];
    /* 0x2A8 */ JPABaseEmitter* mEmitters[2];
} UnkActor_801BD8C0;

s16 fn_801CB7CC(s16 angle);
void fn_8013CB44(void* self, void* arg1, s32 arg2, s32 arg3, s32 arg4);
void fn_800EF008(s16 x, s16 y, s16 z, Mtx dst); // JPAGetXYZRotateMtx
