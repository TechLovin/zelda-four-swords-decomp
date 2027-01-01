// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct AnimFrame {
    /* 0x0 */ u16 mId;
    /* 0x2 */ s16 mDuration; /* -1: last frame, -2: back to the first frame */
} AnimFrame; /* size = 0x4 */

typedef struct UnkStruct_80316E34 {
    /* 0x00 */ s32 mFrameId;
    /* 0x04 */ s32 mState;
    /* 0x08 */ u8 mFrame;
    /* 0x09 */ u8 mTimer;
    /* 0x0A */ u8 unk_0xA[0xC - 0xA];
    /* 0x0C */ s32 mLayer;
    /* 0x10 */ Vec3f mPos;
} UnkStruct_80316E34;

extern const AnimFrame* lbl_804AADB8[4];
extern const s32 lbl_804715A8[4]; /* sound ids */
extern const f32 lbl_805418B8;

s32 fn_8037E9F4(s32 index);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
