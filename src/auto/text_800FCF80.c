// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkVec4f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
    /* 0xC */ f32 w;
} UnkVec4f;

typedef struct UnkActor_800FCF80 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkVec4f unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkVec4f unk_0x080;
    /* 0x090 */ u32 unk_0x090; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0xBC - 0x9C];
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0x108 - 0xC0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x196 - 0x10C];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197;
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u32 mFlags;
    /* 0x23C */ Vec3f unk_0x23C;
    /* 0x248 */ Vec3f unk_0x248;
    /* 0x254 */ u8 unk_0x254;
    /* 0x255 */ u8 unk_0x255;
    /* 0x256 */ u8 unk_0x256;
    /* 0x257 */ u8 unk_0x257;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ s16 unk_0x260;
    /* 0x262 */ s16 unk_0x262;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ f32 mScale;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ u8 mAnimFrame;
    /* 0x279 */ u8 mAnimIndex;
    /* 0x27A */ u8 mAnimTimer;
    /* 0x27C */ s32 mAnim;
    /* 0x280 */ s32 mPrevAnim;
    /* 0x284 */ s16 unk_0x284;
    /* 0x286 */ s16 unk_0x286;
    /* 0x288 */ s32 unk_0x288[2]; /* ids of the second group of 'WRTC' actors */
    /* 0x290 */ u8 unk_0x290[0x2AC - 0x290];
    /* 0x2AC */ u8 mChildCount;
    /* 0x2AD */ u8 unk_0x2AD;
} UnkActor_800FCF80;

extern void* lbl_8053AF80;
extern const f32 lbl_8053BFAC; /* 0.0f */
extern const f32 lbl_8053BFCC; /* 1.0f */
extern const f32 lbl_8053C054; /* -26.0f */
extern const f32 lbl_8053C058; /* -50.0f */
extern const f32 lbl_8053C05C; /* 26.0f */

void fn_800FA6B0(UnkActor_800FCF80* self); /* updates the animation frame */
void fn_801F0E34(UnkActor_800FCF80* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void fn_80458F9C(void* self, u32 fadeCount);
