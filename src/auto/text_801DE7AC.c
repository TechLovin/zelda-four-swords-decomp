// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_801DE7AC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ u8 unk_0x258[0x2A8 - 0x258];
    /* 0x2A8 */ s32 mPlayer;
    /* 0x2AC */ s32 mTargetIds[3]; // the first one that still exists is followed
    /* 0x2B8 */ u8 unk_0x2B8[0x2BC - 0x2B8];
    /* 0x2BC */ s32 mActorId;
    /* 0x2C0 */ u8 unk_0x2C0[0x2C4 - 0x2C0];
    /* 0x2C4 */ Vec2f mTargetPos;
} UnkActor_801DE7AC;

extern const f32 lbl_8053EFBC; /* 4.0f */
extern const f32 lbl_8053F480; /* 0.0f */
extern const f32 lbl_8053F484; /* -0.15f */
extern const f32 lbl_8053F488; /* 0.1f */
extern const f32 lbl_8053F48C; /* 0.15f */
extern const f32 lbl_8053F490; /* 0.3f */
extern const f32 lbl_8053F494; /* -0.1f */

u8 fn_801CCF7C(void);
void fn_801D00B4(UnkActor_801DE7AC* self, s32 player, f32 maxSpeed, Vec2f* out);
void fn_801D01A0(UnkActor_801DE7AC* self, const Vec2f* target, Vec2f* out, f32 maxSpeed);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
