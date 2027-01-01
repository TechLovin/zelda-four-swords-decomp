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

typedef struct UnkStruct_801EB950 {
    /* 0x00 */ u8 unk_0x00[0x58];
} UnkStruct_801EB950; // constructed by fn_801EB950, size unknown

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x11D - 0x48];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x198 - 0x11E];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ UnkStruct_801EB950 unk_0x2A8;
    /* 0x300 */ f32 unk_0x300;
    /* 0x304 */ u8 unk_0x304;
    /* 0x305 */ u8 unk_0x305[0x308 - 0x305];
    /* 0x308 */ Vec3f unk_0x308; /* starting position */
    /* 0x314 */ void* unk_0x314; /* effect */
    /* 0x318 */ void* unk_0x318; /* effect */
} Actor;

/* where the 0xC8-byte entries start is a guess */
typedef struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x71];
    /* 0x71 */ u8 unk_0x71;
    /* 0x72 */ u8 unk_0x72[0xC8 - 0x72];
} UnkEntry_8050EC80; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
} UnkStruct_8050EC80;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x237 - 0x120];
    /* 0x237 */ u8 unk_0x237;
    /* 0x238 */ u8 unk_0x238[0x354 - 0x238];
} UnkStruct_80529DEC; // size 0x354

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_80529DEC lbl_80529DEC;
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern void* lbl_8053AAF8;
extern const f32 lbl_8053C6D0; /* 0.0f */
extern const f32 lbl_8053C6D8; /* 1.0f */
extern const f32 lbl_8053C6E0; /* 255.0f */
extern const f32 lbl_8053C6E4; /* 100.0f */
extern const f32 lbl_8053C6F0; /* 0.5f */

void fn_80118454(void* self);
void* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void); /* returns a lazily constructed singleton */
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_80136798(void* self, s32 arg1, s32 arg2);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801EB710(UnkStruct_801EB950* self, s32 layer, const Vec3f* pos);
void fn_801EE434(void* arg0);
void fn_801F0E34(Actor* actor, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F856C(void); /* actor manager */
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_80230FD0(s32 index, s32 arg1);
void fn_802B3A3C(void* arg0);

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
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
#pragma cplusplus reset
