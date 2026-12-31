// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x218];
    /* 0x230 */ s32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x18];
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x5C];
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
} Actor;

extern const f32 lbl_8053FE8C;
extern const f32 lbl_8053FE90;

s32 fn_801D05F8(Actor* actor, Vec3f* pos, f32 range);

static inline BOOL isFlag(const Actor* actor, s32 flag) {
    return (actor->mFlags & flag) != 0;
}

static inline void onFlag(Actor* actor, s32 flag) {
    actor->mFlags |= flag;
}

void fn_802216E8(Actor* actor, s32 duration) {
    if (!(actor->mFlags & 0x2000)) {
        switch (actor->unk_0x2AC) {
            case 0:
                if (actor->mStateTimer >= duration) {
                    actor->mFlags |= 0x2000;
                }
                break;
            case 1:
                if (fn_801D05F8(actor, &actor->mPos, lbl_8053FE8C) >= 0) {
                    actor->mFlags |= 0x2000;
                }
                break;
            case 2:
                if (fn_801D05F8(actor, &actor->mPos, lbl_8053FE90) >= 0) {
                    actor->mFlags |= 0x2000;
                }
                break;
            case 3:
                if (actor->mStateTimer >= actor->unk_0x2AD) {
                    actor->mFlags |= 0x2000;
                }
                break;
        }
    }
}
