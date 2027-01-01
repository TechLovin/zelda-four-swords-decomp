// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct TVec3f {
    TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 z_ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = z_;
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

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
};

struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 mIndex;
    /* 0x0C */ u8 unk_0x0C[0x30 - 0xC];
    /* 0x30 */ f32 mSpeed;
    /* 0x34 */ u8 unk_0x34[0x38 - 0x34];
}; // size 0x38

/* same actor as in text_8012639C.c */
class UnkActor_8012639C {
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
    /* 0x30 */ virtual void unk_vt30(s32 arg0, s32 arg1);
    /* 0x34 */ virtual u8 unk_vt34();
    /* 0x38 */ virtual void unk_vt38();
    /* 0x3C */ virtual s32 unk_vt3C();

    inline void setState(s32 state);
    inline s32 talk(u16 message);
    inline void setDirection(s32 direction);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x98 - 0x70];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x11D - 0x9C];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x198 - 0x11E];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x234 */ s32 mState;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 mPlayerIndex;
    /* 0x240 */ s32 mFlag;
    /* 0x244 */ AnimPlayer mAnim;
    /* 0x27C */ AnimPlayer mAnim2;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053CA70; /* 0.0f */
extern const f32 lbl_8053CA74;
extern const f32 lbl_8053CA7C; /* 1.0f */
extern const f32 lbl_8053CA8C;

void fn_801D1C18(AnimPlayer* anim);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F5930(UnkActor_8012639C* self);
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
u8 fn_802300EC(s32 player);
void fn_80239914(Rect* rect, s32 layer, s32 id);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
u8 fn_8030C210(void* self, TVec3f* pos);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
void fn_80125EFC(UnkActor_8012639C* self);
}

inline void UnkActor_8012639C::setState(s32 state) {
    mState = state;
    switch (mState) {
        case 0:
            unk_0x230 = 0;
            break;
        case 1:
            unk_vt30(0xFF, 1);
            unk_0x230 = 1;
            unk_0x11D = 1;
            mPlayerIndex = -1;
            break;
        case 2: {
            s32 flag = mFlag;
            if (flag > 0) {
                fn_802D8050(fn_802D6A9C(), flag, 1, 0xFF);
            }
            break;
        }
    }
}

/* Starts a message for the player talking to the actor: the player's index, -1 if there is none. */
inline s32 UnkActor_8012639C::talk(u16 message) {
    Rect rect(unk_0x060);
    rect.move(mPos.x, mPos.y);
    fn_8022FEB8(&rect, mLayer, mId, 1, 0);

    s32 player = fn_8022FD8C(mId);
    if (player < 0) {
        return -1;
    }
    if (!fn_802300EC(player)) {
        return -1;
    }
    TVec3f pos(mPos);
    pos.y -= lbl_8053CA74;
    if (fn_8038AD24(player, message, mId, mLayer, pos, 0x28)) {
        return player;
    }
    return -1;
}

inline void UnkActor_8012639C::setDirection(s32 direction) {
    if (direction >= 0) {
        mDirection = direction;
        if (direction != mAnim.mIndex) {
            fn_801D22DC(&mAnim, direction, 2, 0);
            fn_801D1F14(&mAnim, lbl_8053CA70);
        }
    }
}
#pragma cplusplus reset
