// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ void (*unk_0xA4)(UnkActor* self);
} UnkActorVtable;

struct UnkActor {
    /* 0x000 */ UnkActorVtable* vtable;
    /* 0x004 */ u8 unk_0x004[0x2AC - 0x4];
    /* 0x2AC */ u8 unk_0x2AC[4]; // one flag per player
};

extern const f32 lbl_80542268;
extern const f32 lbl_805422AC;

s32 fn_802314D8(s32 index, const Vec3f* pos);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

