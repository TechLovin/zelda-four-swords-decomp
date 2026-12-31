// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
};

static inline void setTVec3f(const f32* src, f32* dst) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src[2];
    *(__vec2x32float__*)dst = xy;
    dst[2] = z;
}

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

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x83];
    /* 0x83 */ u8 unk_0x83; /* two bits per player */
};

struct UnkClass_8053AED0;

struct UnkStruct_80370A7C {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x198 - 0x8];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x394 - 0x244];
    /* 0x394 */ s32 unk_0x394;
};

extern "C" {
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8053AED0* lbl_8053AED0;
extern const s32 lbl_80474F10[4];
extern const s32 lbl_80474F20[4];
extern const f32 lbl_80542DC4; /* 0.0f */

void fn_803703C8(UnkStruct_80370A7C* self);
void fn_80371D50(UnkStruct_80370A7C* self, s32 arg1);
void fn_8022CA6C(s32 index, s32 arg1, u8 arg2);
void fn_8022FE80(s32 index, s32 arg1, s32 arg2, u8 arg3, u8 arg4);
u8 fn_80230534(s32 index);
u8 fn_80388EEC(s32 playerIdx);
u8 fn_8038BD08(s32 player, s32 message, s32 layer, TVec3f pos, s32 arg4);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 arg1, s32 arg2, s32 arg3);
}

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline u32 getPlayerMode(s32 player) {
    return (lbl_8053AAF8->unk_0x83 >> (player * 2)) & 3;
}

extern "C" void fn_80370A7C(UnkStruct_80370A7C* self) {
    fn_803703C8(self);
    if (self->unk_0x240 != 0) {
        if (self->unk_0x240 == 1) {
            TVec3f pos(getFbWidth(lbl_8053A980) / 2.0f, getEfbHeight(lbl_8053A980) / 2.0f, lbl_80542DC4);
            fn_8022FE80(0, self->unk_0x4, self->unk_0x198, 1, 0);
            if (fn_8038BD08(0, lbl_80474F10[self->unk_0x394], self->unk_0x4, pos, 0x22)) {
                return;
            }
        }
    } else {
        fn_8022FE80(0, self->unk_0x4, self->unk_0x198, 1, 0);
        if (fn_80388EEC(0)) {
            fn_80230534(0);
            fn_8022CA6C(0, 5, 0);
            self->unk_0x230 = 7;
            fn_80371D50(self, lbl_80474F20[self->unk_0x394]);
            if (getPlayerMode(0) == 2) {
                fn_8043D67C(lbl_8053AED0, 0x50B, 0, 0);
            } else {
                fn_8043D67C(lbl_8053AED0, 0x50C, 0, 0);
            }
        }
    }
}
