// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkEffect UnkEffect;
typedef struct UnkClass_8012A364 UnkClass_8012A364;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkVtable_8049E610 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u8 (*unk_0x34)(UnkClass_8012A364* self);
} UnkVtable_8049E610;

/* Built by fn_8012A364. */
struct UnkClass_8012A364 {
    /* 0x000 */ UnkVtable_8049E610* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230; /* flag number, from mParams */
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mState;
    /* 0x23C */ UnkEffect* mEffects[5]; /* released by fn_801EE434 */
};

extern const u16 lbl_80465098[5]; /* effect ids while the flag isn't set */
extern const u16 lbl_804650A4[5]; /* effect ids once the flag is set */
extern const f32 lbl_8053CB48; /* 1.0f */
extern const f32 lbl_8053CB4C; /* -40.0f */
extern const f32 lbl_8053CB50; /* -64.0f */
extern const f32 lbl_8053CB54; /* 40.0f */
extern const f32 lbl_8053CB58; /* 64.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkClass_8012A364* self, u32 soundId, s32 arg2);
void fn_801F5938(UnkClass_8012A364* self);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
