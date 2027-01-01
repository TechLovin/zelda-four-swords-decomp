// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
} UnkScene;

typedef struct UnkStruct_80119E5C {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
} UnkStruct_80119E5C; // returned by fn_80119DD0, size unknown

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
} Actor;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern void* lbl_8053AF80;     /* sound object */

void fn_80118454(void* self);
BOOL fn_801184F0(void* self, u8 resetInstance);
void* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80119998(UnkStruct_80119E5C* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
UnkStruct_80119E5C* fn_80119DD0(void); /* returns a lazily constructed singleton */
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F3668(void* actor);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
UnkScene* fn_802D6A9C(void);
void fn_802D9FF4(UnkScene* self, s32 arg1, s32 arg2);
void fn_802DA8DC(UnkScene* self);
void fn_80458F9C(void* self, u32 fadeCount);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline void setUnk1(UnkStruct_80119E5C* self, u8 value) {
    self->unk_0x1 = value;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

/* two effects in the middle of the screen */
static inline void createEffects(Actor* self) {
    Vec3f pos;
    UnkBox box;

    box = fn_802D6A9C()->unk_0xCC;
    pos.x = 0.5f * (box.left - box.right) + box.right;
    pos.y = 0.5f * (box.top - box.bottom) + box.bottom;
    pos.z = 0.0f;
    fn_8013CC50(self->mLayer, &pos, 0x33C, 1, 2, 0, 0, 1, 1.0f);
    fn_8013CC50(self->mLayer, &pos, 0x33D, 1, 2, 0, 0, 1, 1.0f);
}

#pragma cplusplus on
struct TVec3f {
    TVec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other;
        z = other.z;
        *(__vec2x32float__*)this = xy;
    }

    f32 x;
    f32 y;
    f32 z;
};

extern "C" u8 fn_8038BD08(s32 player, s32 message, s32 layer, TVec3f pos, s32 arg4);

extern "C" void fn_80128728(Actor* self, s32 state) {
    switch (state) {
        case 0:
            fn_80119998(fn_80119DD0(), 180, 0, 0, 0, 0, 0, 0);
            setUnk1(fn_80119DD0(), 1);
            break;
        case 1:
            fn_80458FF0(lbl_8053AF80, 0x0100002C, 0, 0);
            fn_80118454(fn_8011921C());
            setUnk1(fn_80119DD0(), 0);
            break;
        case 2:
            break;
        case 3:
            fn_80119998(fn_80119DD0(), 180, 0, 1, 0, 0, 0, 0);
            setUnk1(fn_80119DD0(), 0);
            break;
        case 4: {
            Vec3f pos;
            UnkBox box;

            fn_80458F9C(lbl_8053AF80, 60);
            setUnk1(fn_80119DD0(), 0);
            box = fn_802D6A9C()->unk_0xCC;
            Vec3f_set(&pos, 0.5f * (box.left - box.right) + box.right, 0.5f * (box.top - box.bottom) + box.bottom, 0.0f);
            fn_8013CC50(self->mLayer, &pos, 0x33C, 1, 2, 0, 0, 1, 1.0f);
            fn_8013CC50(self->mLayer, &pos, 0x33D, 1, 2, 0, 0, 1, 1.0f);
            break;
        }
        case 5: {
            TVec3f pos(getFbWidth(lbl_8053A980) / 2.0f, getEfbHeight(lbl_8053A980) / 2.0f - 40.0f, 0.0f);
            fn_8022FE80(0, self->mLayer, self->mId, 1, 0);
            if (fn_8038BD08(0, 0x231, self->mLayer, pos, 0x62)) {
                fn_80118454(fn_8011921C());
            }
            break;
        }
        case 6:
            fn_80458FF0(lbl_8053AF80, 0x0100001D, 0, 0);
            fn_801F9484(fn_801F856C(), 'SEV2', self->mLayer, &self->mPos, 0x2000, -1, -1);
            break;
        case 7: {
            TVec3f pos(getFbWidth(lbl_8053A980) / 2.0f, getEfbHeight(lbl_8053A980) / 2.0f - 40.0f, 0.0f);
            fn_8022FE80(0, self->mLayer, self->mId, 1, 0);
            if (fn_8038BD08(0, 0x23C, self->mLayer, pos, 0x62)) {
                fn_80118454(fn_8011921C());
            }
            break;
        }
        case 8:
            fn_80119998(fn_80119DD0(), 270, 0, 2, 0, 0, 60, 0);
            fn_80458F9C(lbl_8053AF80, 150);
            break;
        case 9: {
            s32 id = fn_801F7A08(fn_801F856C(), 'SEV2');
            if (id >= 0) {
                void* actor = fn_801F666C(fn_801F856C(), id);
                if (actor != 0) {
                    fn_801F3668(actor);
                }
            }
            break;
        }
        case 10:
            fn_801184F0(fn_8011921C(), FALSE);
            fn_802D9FF4(fn_802D6A9C(), 2, 4);
            fn_802DA8DC(fn_802D6A9C());
            break;
    }
    self->mState = state;
}
