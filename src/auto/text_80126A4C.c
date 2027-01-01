// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Rect {
    void set(f32 newLeft, f32 newTop, f32 newRight, f32 newBottom) {
        left = newLeft;
        top = newTop;
        right = newRight;
        bottom = newBottom;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct AnimPlayer;
struct UnkActorList;

struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
};

/* The path of a 'RAIL' actor, see text_800FE3EC.c */
struct UnkStruct_800FD498 {
    /* 0x00 */ u8 unk_0x00[0xC8];
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
};

/* Same actor as in text_80127958.c and text_80126F1C.c */
class UnkActor_80126A4C {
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
    /* 0x3C */ virtual s32 unk_vt3C(); // switch index

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ Rect unk_0x070;
    /* 0x080 */ Rect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11D - 0x94];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x230 - 0x11E];
    /* 0x230 */ u32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mRailId;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x250 - 0x248];
    /* 0x250 */ s32 unk_0x250; // timer
    /* 0x254 */ s32 mBrightness;
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259;
    /* 0x25A */ u8 unk_0x25A[0x260 - 0x25A];
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ Vec3f unk_0x270; // where 'SPFR' appears
    /* 0x27C */ u8 mAnim[0x2B4 - 0x27C]; // AnimPlayer
    /* 0x2B4 */ UnkStruct_800FD498 mRail;
    /* 0x37C */ UnkEffect* mEffect1;
    /* 0x380 */ UnkEffect* mEffect2;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053CAA0; /* 8.0f */
extern const f32 lbl_8053CAA4; /* 1.0f */
extern const f32 lbl_8053CAA8; /* 0.0f */
extern const f32 lbl_8053CAB8;
extern const f32 lbl_8053CABC;
extern const f32 lbl_8053CAC0;

u8 fn_800FD894(UnkStruct_800FD498* self, s32 type, u8* indices, s32 max);
Vec3f fn_800FDC70(const UnkStruct_800FD498* self, Vec3f pos, s32 frames, u8 idx);
s32 fn_800FE3EC(UnkStruct_800FD498* self, s32 id, Vec3f pos, s32 type);
Vec3f* fn_80127F90(UnkActorList* list);
void fn_80128074(UnkActorList* list);
void fn_80128228(UnkActorList* list);
u8 fn_8012824C(UnkActorList* list);
UnkActorList* fn_801283E8(void);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                       f32 scale);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor_80126A4C* actor, u32 soundId, s32 arg2);
void fn_801F3668(UnkActor_80126A4C* self);
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80236554(s32 index, s32 arg1, u8 arg2);
void fn_80237524(s32 index, s32 arg1);
s32 fn_80237810(s32 index);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
}

static inline void createEffects(UnkActor_80126A4C* self) {
    Vec3f pos(self->mPos);

    pos.x += lbl_8053CAA0;
    self->mEffect1 = fn_8013CC50(self->mLayer, &pos, 0x183, 0, -1, NULL, NULL, 1, lbl_8053CAA4);
    self->mEffect2 = fn_8013CC50(self->mLayer, &pos, 0x184, 0, -1, NULL, NULL, 1, lbl_8053CAA4);
}

static inline void stopEffect(UnkEffect* effect) {
    if (effect != NULL) {
        effect->mFlags |= 1;
        effect->unk_0x24 = 1;
    }
}
#pragma cplusplus reset
