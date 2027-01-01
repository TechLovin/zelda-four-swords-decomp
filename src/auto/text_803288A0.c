// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec2f {
    Vec2f() {}
    Vec2f(f32 px, f32 py) {
        x = px;
        y = py;
    }

    f32 x;
    f32 y;
};

struct Vec3f {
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

    Rect(f32 l, f32 t, f32 r, f32 b) {
        left = l;
        top = t;
        right = r;
        bottom = b;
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

class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x70 - 0x18];
    /* 0x070 */ Rect unk_0x070; /* relative to mPos */
    /* 0x080 */ u8 unk_0x080[0x90 - 0x80];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x9C - 0x94];
    /* 0x09C */ s32 unk_0x09C;
    /* 0x0A0 */ u8 unk_0x0A0[0x114 - 0xA0];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x11C - 0x118];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 unk_0x23C; /* table index in fn_80328850, counts to 7 in state 1 */
};

extern "C" {
extern const f32 lbl_80541CB8; /* 1.0f */
extern const f32 lbl_80541CBC;
extern const f32 lbl_80541CC0;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
u8 fn_802379E4(s32 player, const Vec3f* pos);
u8 fn_80239638(s32 id);
void fn_80239914(Rect* rect, s32 layer, s32 id);
s32 fn_8023BB50(Rect* rect, s32 layer, Vec2f* pos, s32 arg3);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803288A0(UnkActor* self) {
    if ((self->unk_0x090 & 1) == 1 && self->unkVirtual_0x34() == 1) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_80541CB8);
        self->unk_0x11C = FALSE;
        return;
    }

    Rect rect(self->unk_0x070);
    Rect bounds(lbl_80541CBC, lbl_80541CBC, lbl_80541CC0, lbl_80541CC0);
    Vec2f pos;
    pos.x = self->mPos.x;
    pos.y = self->mPos.y;
    rect.move(pos.x, pos.y);
    bounds.move(pos.x, pos.y);

    switch (self->mState) {
        case 0:
        case 1: {
            fn_80239914(&bounds, self->mLayer, self->mId);
            s32 hit = fn_801F2B7C(self, self->unk_0x114, -1, 1);
            s32 player = fn_801F285C(self, 0, 0, 1, -1);
            if (hit > 0 || player >= 0 || self->unk_0x09C >= 0 || fn_8023BB50(&rect, self->mLayer, &pos, 1) >= 0) {
                if (self->mState == 0) {
                    fn_801F0E34(self, 0x50080, 0);
                }
                if (player >= 0) {
                    fn_802379E4(player, &self->mPos);
                }
                self->mState = 1;
                self->unk_0x23C = 0;
            }
            break;
        }
    }

    if (self->mState == 1) {
        fn_80239638(self->mId);
        self->unk_0x23C++;
        if (self->unk_0x23C >= 7) {
            self->unk_0x23C = 0;
            self->mState = 0;
        }
    }
}
#pragma cplusplus reset
