// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

typedef struct UnkStruct_8021693C {
    /* 0x00 */ UnkActor* mActor;
    /* 0x04 */ UnkRect mRect; /* relative to the actor */
    /* 0x14 */ s32 unk_0x14;
} UnkStruct_8021693C;

extern const f32 lbl_8053FC00; // 0.0f
extern const f32 lbl_8053FC04;

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_80239B64(s32 index, const UnkRect* rect, s32 layer, s32 arg3, u8 arg4, u8 arg5);
