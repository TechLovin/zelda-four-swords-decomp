// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

/* Destroyed by fn_801B3CD0. */
typedef struct UnkActor_801B3B7C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x80 - 0x48];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11E - 0x94];
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F[0x198 - 0x11F];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A8 - 0x19C];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x2F8 - 0x1A9];
    /* 0x2F8 */ s32 unk_0x2F8;
    /* 0x2FC */ u8 unk_0x2FC;
    /* 0x2FD */ u8 unk_0x2FD[0x300 - 0x2FD];
    /* 0x300 */ s32 unk_0x300;
    /* 0x304 */ s32 unk_0x304;
    /* 0x308 */ s32 unk_0x308;
    /* 0x30C */ s32 unk_0x30C;
    /* 0x310 */ s32 unk_0x310;
    /* 0x314 */ s32 unk_0x314;
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ s32 mLimitId; /* id of the 'LIMT' actor */
    /* 0x328 */ s32 unk_0x328;
    /* 0x32C */ u8 unk_0x32C;
    /* 0x32D */ u8 unk_0x32D;
    /* 0x32E */ u8 unk_0x32E[0x330 - 0x32E];
    /* 0x330 */ s32 unk_0x330;
    /* 0x334 */ Vec3f unk_0x334;
    /* 0x340 */ f32 unk_0x340;
} UnkActor_801B3B7C;

/* The 'LIMT' actor */
typedef struct UnkLimitActor_801B3B7C {
    /* 0x000 */ u8 unk_0x000[0x24C];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* id of the actor it belongs to */
    /* 0x254 */ f32 unk_0x254;
} UnkLimitActor_801B3B7C;

extern u8 lbl_8053ABE8;
extern s32 lbl_8053ABEC;
extern u8 lbl_8053ABF0;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_8053E934;          /* 0.0f */
extern const f32 lbl_8053E944;          /* -8.0f */
extern const f32 lbl_8053E94C;          /* 8.0f */
extern const f32 lbl_8053E970;          /* -28.0f */
extern const f32 lbl_8053E9B4;          /* -4.0f */
extern const f32 lbl_8053E9B8;          /* 4.0f */

void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_8022ADE4(void);
void fn_8043A450(UnkClass_8053AED0* self, s32 world, s32 level);

void fn_801B3B7C(UnkActor_801B3B7C* self) {
    s32 id;

    lbl_8053ABF0 = 0;
    self->unk_0x080 = lbl_8053E9B4;
    self->unk_0x084 = lbl_8053E944;
    self->unk_0x088 = lbl_8053E9B8;
    self->unk_0x08C = lbl_8053E94C;
    self->unk_0x30C = 0;
    self->unk_0x310 = 0;
    self->unk_0x314 = 0;
    self->unk_0x318 = 0;
    self->unk_0x31C = 0;
    self->unk_0x300 = 0;
    self->unk_0x304 = 0;
    self->unk_0x308 = 0;
    self->unk_0x330 = self->mParams & 7;
    self->unk_0x328 = 5;
    self->mLimitId = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, &self->mPos, 0, -1, -1);
    self->unk_0x11E = 1;
    fn_8022ADE4();
    id = self->mLimitId;
    if (id >= 0) {
        UnkLimitActor_801B3B7C* limit = fn_801F666C(fn_801F856C(), id);
        if (limit != NULL) {
            s32 value = self->unk_0x328;
            limit->unk_0x250 = self->mId;
            limit->unk_0x254 = lbl_8053E970;
            limit->unk_0x24C = value;
        }
    }
    fn_8043A450(lbl_8053AED0, 6, 3);
    self->unk_0x320 = 1;
    self->unk_0x334.x = self->unk_0x334.y = self->unk_0x334.z = lbl_8053E934;
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053E934;
    self->unk_0x340 = self->mPos.y;
    lbl_8053ABEC = 0;
    self->unk_0x2FC = 0;
    self->unk_0x32D = 0;
    self->unk_0x32C = 0;
    self->unk_0x1A8 = 0;
    lbl_8053ABE8 = 0;
    self->unk_0x2F8 = 0;
}
