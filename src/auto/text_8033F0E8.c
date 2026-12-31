// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 pad_0x0[0x3C];
    /* 0x3C */ s32 (*unk_0x3C)(UnkActor* self);
} UnkActorVtable;

struct UnkActor {
    /* 0x000 */ UnkActorVtable* vtable;
    /* 0x004 */ u8 pad_0x4[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 pad_0x70[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s16 unk_0x25C;
    /* 0x25E */ u8 unk_0x25E;
    /* 0x25F */ u8 unk_0x25F;
    /* 0x260 */ u8 unk_0x260;
    /* 0x261 */ u8 unk_0x261;
    /* 0x262 */ u8 unk_0x262;
};

extern const f32 lbl_80542210; // 0.0f
extern const f32 lbl_8054221C; // 1.0f
extern const f32 lbl_80542240; // -8.4f
extern const f32 lbl_80542244; // 8.4f
extern const f32 lbl_80542248; // -12.0f
extern const f32 lbl_8054224C; // 12.0f
extern const f32 lbl_80542250; // -18.0f
extern const f32 lbl_80542254; // 18.0f
