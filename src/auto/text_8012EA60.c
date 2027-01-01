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

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

static inline bool areAllPlayersInside(const UnkActor_8012ED40* self) {
    TBox2 box;

    box.x0 = self->unk_0x60;
    box.y0 = self->unk_0x64;
    box.x1 = self->unk_0x68;
    box.y1 = self->unk_0x6C;
    box.x0 += self->mPos.x;
    box.y0 += self->mPos.y;
    box.x1 += self->mPos.x;
    box.y1 += self->mPos.y;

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
            if (!box.isInside(*fn_8023E724(i))) {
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

#pragma cplusplus on
extern "C" void fn_8012EA60(UnkActor_8012ED40* self) {
    fn_801F5930(self);
    switch (self->mState) {
    case 2:
        break;
    case 0:
        if ((!self->unk_vt3C() || self->unk_vt34()) && areAllPlayersInside(self)) {
            setState(self, 2);
        }
        break;
    case 1:
        self->mTimer++;
        if (self->mTimer == 120) {
            setState(self, 2);
        }
        break;
    }
}
#pragma cplusplus reset
