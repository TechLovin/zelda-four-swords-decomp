// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

/* Set up by fn_8012ED40. */
class UnkActor_8012ED40 {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();
    /* 0x38 */ virtual void unk_vt38();
    /* 0x3C */ virtual s32 unk_vt3C();

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60; /* left */
    /* 0x064 */ f32 unk_0x64; /* top */
    /* 0x068 */ f32 unk_0x68; /* right */
    /* 0x06C */ f32 unk_0x6C; /* bottom */
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 mTimer;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void); /* returns a lazily constructed singleton */
void fn_80136798(void* self, s32 arg1, s32 arg2);
void fn_801F5930(UnkActor_8012ED40* self);
u8 fn_80230188(s32 player);
u8 fn_8023077C(void);
u8 fn_8023561C(s32 player);
const Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023EA28(s32 player);
u8 fn_8023F264(s32 player);
void* fn_802D6A9C(void);
void fn_802D9FF4(void* self, s32 arg1, s32 arg2);
}

static inline bool isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    return pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom;
}

static inline bool areAllPlayersInside(const UnkActor_8012ED40* self) {
    f32 left = self->unk_0x60 + self->mPos.x;
    f32 top = self->unk_0x64 + self->mPos.y;
    f32 right = self->unk_0x68 + self->mPos.x;
    f32 bottom = self->unk_0x6C + self->mPos.y;

    for (s32 i = 0; i < 4; i++) {
        if (lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) {
            if (!fn_8023F264(i)) {
                return false;
            }
            if (fn_8023EA28(i)) {
                return false;
            }
            if (!fn_8023561C(i)) {
                return false;
            }
            if (fn_80230188(i)) {
                return false;
            }
            if (!isInside(fn_8023E724(i), left, top, right, bottom)) {
                return false;
            }
        }
    }
    return true;
}

static inline void setState(UnkActor_8012ED40* self, s32 state) {
    self->mState = state;
    switch (self->mState) {
    case 0:
        break;
    case 1:
        fn_8023077C();
        fn_80119998(fn_80119DD0(), 60, 0, 1, 0, 1, 90, 0);
        break;
    case 2:
        fn_802D9FF4(fn_802D6A9C(), self->unk_0x234, self->unk_0x238);
        fn_80136798(lbl_8053AAF8, 0xF, 0);
        break;
    }
}

#pragma cplusplus reset
