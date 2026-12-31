/* Functions from 0x8035DAD8 to 0x8035DBB4, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct UnkStruct_8035DAD8 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ s16 mAngle;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ s16 unk_0x270;
    /* 0x272 */ u8 unk_0x272;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
} UnkStruct_8035DAD8;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const s32 lbl_80472718[];
extern const s16 lbl_80472748[];
extern const f32 lbl_80542930;
extern const f32 lbl_80542940;
extern const f32 lbl_80542950;
extern const f32 lbl_80542954;
extern const f32 lbl_80542980;
extern const f32 lbl_80542984;

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

void fn_8035DAD8(UnkStruct_8035DAD8* self) {
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 8;
    self->unk_0x24C = 0;
    self->unk_0x250 = lbl_80472718[self->unk_0x90 & 7];
    self->unk_0x254 = lbl_80542954;
    self->unk_0x258 = lbl_80542980;
    self->unk_0x25C = lbl_80542940;
    self->mAngle = lbl_80472748[self->unk_0x90 & 7];
    self->unk_0x264 = lbl_80542984;
    self->unk_0x268 = lbl_80542950;
    self->unk_0x26C = lbl_80542930;
    self->unk_0x270 = 0;
    self->unk_0x272 = 0;
    self->mPos.x = self->unk_0x264 + self->unk_0x258 * cosShort(self->mAngle);
    self->mPos.y = self->unk_0x268 + self->unk_0x25C * sinShort(self->mAngle);
    self->unk_0x274 = 0;
    self->unk_0x278 = 0;
}
