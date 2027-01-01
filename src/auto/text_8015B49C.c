// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Same class as in text_801597EC.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x90 - 0x48];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mItem;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x24C - 0x248];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 mPlayer;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260; /* id of the 'STPN' actor */
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274; /* player index */
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ Vec3f unk_0x27C;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290; /* id of the 'BBMB' actor */
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ Vec3f unk_0x29C;
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x96 - 0x80];
    /* 0x96 */ u8 unk_0x96;
} UnkStruct_8053AAF8;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern s32 lbl_804A0170[12];            /* value of each item below 12 */
extern const f32 lbl_8053D480;          /* 22.0f */
extern const f32 lbl_8053D4AC;          /* 0.0f */

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
void fn_802362C4(s32 player, s32 amount);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8043D874(UnkClass_8053AED0* self, s32 player, s32 amount, u8 arg3);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
