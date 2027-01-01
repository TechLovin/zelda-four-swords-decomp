// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct UnkBox {
    f32 x, y, width, height;
} UnkBox;

/* constructed by fn_802007A0 */
typedef struct UnkActor_802007A0 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3 mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x11C - 0x9C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mAnimTimer;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 mAnimStep;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 mAnimFrame;
    /* 0x250 */ s32 mAnim;
    /* 0x254 */ s32 mPrevAnim;
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ Vec3 unk_0x264;
    /* 0x270 */ Vec3 unk_0x270;
    /* 0x27C */ Vec3 unk_0x27C;
    /* 0x288 */ Vec3 unk_0x288[4];
    /* 0x2B8 */ void* unk_0x2B8[2];
} UnkActor_802007A0;

extern void* lbl_8053AF80;
extern const f32 lbl_8053E8E4; /* 0.0f */
extern const f32 lbl_8053E8E8;
extern const f32 lbl_8053E928;

void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void);
void fn_801B2138(UnkActor_802007A0* self, s32 anim);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
u8 fn_802D800C(void* self, s32 bit);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
void fn_80458F9C(void* self, u32 fadeCount);

static inline void UnkBox_set(UnkBox* box, f32 x, f32 y, f32 width, f32 height) {
    box->x = x;
    box->y = y;
    box->width = width;
    box->height = height;
}

static inline void Vec3_copy(Vec3* dst, const Vec3* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
