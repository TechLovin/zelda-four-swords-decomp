// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

static inline void setVec3f(const f32* src, f32* dst) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src[2];

    dst[2] = z;
    *(__vec2x32float__*)dst = xy;
}

struct TVec3f {
    TVec3f(const TVec3f& other) {
        setVec3f(&other.x, &x);
    }

    f32 x;
    f32 y;
    f32 z;
};

struct Rect {
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void move(const f32& x, const f32& y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

struct UnkAnim;

struct UnkActor_80133DD0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mColorIndex;
    /* 0x238 */ s32 mPlayerIndex;
    /* 0x23C */ f32 mSpeed;
    /* 0x240 */ u8 mAnim[0x278 - 0x240]; // UnkAnim, size not known
    /* 0x278 */ void* mEmitters[2];
};

extern "C" {
extern const s32 lbl_804652A4[]; // message of each color
extern const f32 lbl_8053CD34;   // 0.0f
extern const f32 lbl_8053CD38;
extern const f32 lbl_8053CD3C;
extern const f32 lbl_8053CD40;
extern const f32 lbl_8053CD44;

void fn_801339EC(UnkActor_80133DD0* self);
s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_801D1C18(UnkAnim* anim);
void fn_801EE434(void* arg0);
void fn_801F3668(UnkActor_80133DD0* self);
void fn_801F5930(UnkActor_80133DD0* self);
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
void fn_80239914(Rect* rect, s32 layer, s32 id);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

// Starts a message for the player talking to the actor: the player's index, -1 if there is none.
static inline s32 talk(UnkActor_80133DD0* self, s32 message) {
    Rect rect(self->unk_0x060);
    rect.move(self->mPos.x, self->mPos.y);
    fn_8022FEB8(&rect, self->mLayer, self->mId, 1, 0);

    s32 player = fn_8022FD8C(self->mId);
    if (player < 0 || player >= 4) {
        return -1;
    }
    if (!fn_802300EC(player)) {
        return -1;
    }
    if (fn_8038AD24(player, message, self->mId, self->mLayer, self->mPos, 0x28)) {
        return player;
    }
    return -1;
}

static inline void setState(UnkActor_80133DD0* self, s32 state) {
    self->mState = state;
    switch (self->mState) {
        case 0:
            self->mPlayerIndex = -1;
            break;
        case 1:
            break;
        case 2:
            self->mSpeed = lbl_8053CD34;
            break;
        case 3:
            for (s32 i = 0; i < 2; i++) {
                fn_801EE434(self->mEmitters[i]);
                self->mEmitters[i] = NULL;
            }
            fn_801F3668(self);
            break;
    }
}

#pragma cplusplus reset
