// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

// JGeometry::TBox2<f32>
struct TBox2 {
    void set(f32 left, f32 top, f32 right, f32 bottom) {
        x0 = left;
        y0 = top;
        x1 = right;
        y1 = bottom;
    }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

class UnkActor_80319B4C {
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1); // turns the actor's flag on or off
    /* 0x34 */ virtual bool unkVirtual_0x34();                   // is the flag on

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ TBox2 unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u32 unk_0x238; // kind, from mParams
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u32 unk_0x240; // 1: hidden while the flag is on, 2: while it is off
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ TBox2 unk_0x248;
    /* 0x258 */ s32 unk_0x258; // id of the 'SNPC' actor this one belongs with
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270;
};

struct UnkActorManager;
struct UnkScene;

extern "C" {
extern const f32 lbl_80541904; /* 48.0f */
extern const f32 lbl_80541908; /* -10.0f */
extern const f32 lbl_8054190C; /* -2.0f */
extern const f32 lbl_80541910; /* 16.0f */
extern const f32 lbl_80541914; /* 18.0f */
extern const f32 lbl_80541918; /* -8.0f */
extern const f32 lbl_8054191C; /* 8.0f */

void* fn_801F666C(UnkActorManager* manager, s32 id);
UnkActorManager* fn_801F856C(void);
s32 fn_801F9484(UnkActorManager* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);
u8 fn_802D7F40(UnkScene* self, s32 arg1);
u8 fn_802D800C(UnkScene* self, s32 bit);
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80319B4C(UnkActor_80319B4C* self) {
    self->unk_0x230 = 0;
    self->unk_0x234 = -1;
    self->unk_0x244 = (self->mParams & 0xFFF) + 299;
    self->unk_0x258 = -1;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x264 = 2;
    self->unk_0x268 = 0;

    switch ((self->mParams >> 16) & 0xF) {
        case 0:
            self->unk_0x238 = 0;
            self->unk_0x23C = 0;
            self->unk_0x26C = 0;
            break;
        case 1:
            self->unk_0x238 = 1;
            self->unk_0x23C = 2;
            self->unk_0x26C = 0x2F;
            break;
        case 2:
            self->unk_0x238 = 1;
            self->unk_0x23C = 1;
            self->unk_0x26C = 0xC3;
            break;
        case 3:
            self->unk_0x238 = 2;
            self->unk_0x23C = 1;
            self->unk_0x26C = 0x12E;
            if (fn_802D7F40(fn_802D6A9C(), 2) == 1) {
                self->unk_0x11C = 0;
            }
            break;
        case 4:
            self->unk_0x238 = 3;
            self->unk_0x23C = 1;
            self->unk_0x26C = 0x130;
            break;
        case 5:
            self->unk_0x238 = 4;
            self->unk_0x23C = 3;
            self->unk_0x26C = 0x530;
            self->unk_0x25C |= self->unk_0x264 << 1;
            break;
        case 6:
            self->unk_0x238 = 5;
            self->unk_0x23C = 1;
            self->unk_0x26C = 0x132;
            self->unk_0x244 = 0x580;
            self->unk_0x264 = 0;
            break;
        case 7: {
            Vec3f pos;

            Vec3f_copy(&pos, &self->mPos);
            pos.x += lbl_80541904;
            self->unk_0x258 = fn_801F9484(fn_801F856C(), 'SNPC', self->mLayer, &pos, 0x80000, -1, -1);

            s32 id = self->unk_0x258;
            if (id >= 0) {
                ((UnkActor_80319B4C*)fn_801F666C(fn_801F856C(), id))->unk_0x258 = self->mId;
            }
            self->unk_0x238 = 6;
            self->unk_0x23C = 1;
            self->unk_0x26C = 0x126;
            self->unk_0x244 = 0x591;
            self->unk_0x260 = 10;
            if (fn_802D800C(fn_802D6A9C(), 0x1F) == 1) {
                self->unk_0x264 = 3;
            }
            break;
        }
        case 8:
            self->unk_0x238 = 7;
            self->unk_0x23C = 1;
            self->unk_0x26C = 0x120;
            self->unk_0x244 = 0x58E;
            self->unk_0x260 = 20;
            if (fn_802D800C(fn_802D6A9C(), 0x1E) == 1) {
                self->unk_0x264 = 3;
            }
            break;
        case 9:
            self->unk_0x238 = 8;
            self->unk_0x23C = 2;
            self->unk_0x26C = 0x315;
            break;
        case 10:
            self->unk_0x238 = 2;
            self->unk_0x23C = 2;
            self->unk_0x26C = 0x37E;
            self->unk_0x260 = 60;
            if (fn_802D7F40(fn_802D6A9C(), 2) == 1) {
                self->unk_0x11C = 0;
            }
            break;
    }

    if (self->unk_0x238 == 0) {
        self->unk_0x248.set(lbl_80541908, lbl_8054190C, lbl_80541910, lbl_80541914);
    } else {
        self->unk_0x248.set(lbl_80541918, lbl_80541918, lbl_8054191C, lbl_8054191C);
    }
    self->unk_0x060 = self->unk_0x248;

    if (self->mParams >> 27) {
        self->unk_0x240 = (self->mParams >> 24) & 3;

        bool isOn = self->unkVirtual_0x34();
        if ((self->unk_0x240 == 1 && isOn == true) || (self->unk_0x240 == 2 && !isOn)) {
            self->unk_0x270 = 0;
        } else {
            self->unk_0x270 = 1;
        }
    } else {
        self->unk_0x240 = 0;
        self->unk_0x270 = 1;
    }
}
#pragma cplusplus reset
