// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

typedef struct UnkAnim UnkAnim;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x60;
    /* 0x070 */ Rect unk_0x70;
    /* 0x080 */ Rect unk_0x80;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u16 unk_0x94; /* index in the lbl_804C7E70 list */
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x11D - 0x118];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x196 - 0x11E];
    /* 0x196 */ u8 unk_0x196;
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x32C - 0x25C];
    /* 0x32C */ Vec3f unk_0x32C; /* spawn position */
    /* 0x338 */ u8 unk_0x338[0x33C - 0x338];
    /* 0x33C */ u16 unk_0x33C;
    /* 0x33E */ u8 unk_0x33E[0x340 - 0x33E];
    /* 0x340 */ u8 mAnim[0x524 - 0x340]; /* UnkAnim */
    /* 0x524 */ u32 unk_0x524;
    /* 0x528 */ u8 unk_0x528[0x55E - 0x528];
    /* 0x55E */ u8 unk_0x55E;
} UnkActor;

typedef struct UnkStruct_804C7E70 {
    /* 0x00 */ u16 unk_0x0; /* flags */
    /* 0x02 */ u16 unk_0x2;
    /* 0x04 */ u16 unk_0x4;
    /* 0x06 */ u8 unk_0x06[0x54 - 0x6];
    /* 0x54 */ Vec3f unk_0x54;
} UnkStruct_804C7E70;

extern const f32 lbl_8053EE08; /* 0.0f */
extern const f32 lbl_8053EE28; /* 1.0f */
extern const f32 lbl_8053EE50; /* -1.0f */

void fn_800FEB78(UnkAnim* self, s32 anim);
UnkStruct_804C7E70* fn_801C0D70(void); /* returns the lbl_804C7E70 singleton */
u16 fn_801C14A8(UnkStruct_804C7E70* self, s32 value);
void fn_801D0ED0(UnkActor* self);
void fn_802157B8(u32* flags, u8 type);

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_copy(Rect* self, const Rect* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

static inline s32 clamp(s32 value, s32 min, s32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}

void fn_801C544C(UnkActor* self) {
    UnkStruct_804C7E70* manager;
    u32 type;

    fn_801D0ED0(self);
    self->unk_0x94 = fn_801C14A8(fn_801C0D70(), self->unk_0x198);
    type = (self->unk_0x90 >> 5) & 7;
    if (type == 1 || type == 2) {
        self->unk_0x230 |= 0x6000;
        manager = fn_801C0D70();
        manager->unk_0x54.x = self->mPos.x;
        manager->unk_0x54.y = self->mPos.y;
        manager->unk_0x54.z = self->mPos.z;
        switch (type) {
            case 1:
                fn_801C0D70()->unk_0x0 |= 2;
                break;
            case 2:
                fn_801C0D70()->unk_0x0 |= 4;
                break;
        }
    } else if (type == 3) {
        self->unk_0x230 |= 0x4000;
    }
    if (self->unk_0x230 & 0x4000) {
        fn_801C0D70()->unk_0x2++;
    }
    self->unk_0x55E = self->unk_0x90 >> 20;
    if (self->unk_0x55E == 0) {
        self->unk_0x55E = 10;
    }
    fn_802157B8(&self->unk_0x524, clamp(self->unk_0x90 & 0x1F, 0, 8));
    Rect_set(&self->unk_0x60, lbl_8053EE28, lbl_8053EE28, lbl_8053EE50, lbl_8053EE50);
    Rect_copy(&self->unk_0x70, &self->unk_0x60);
    Rect_set(&self->unk_0x80, lbl_8053EE28, lbl_8053EE28, lbl_8053EE50, lbl_8053EE50);
    self->unk_0xB0 = 0x50303;
    self->unk_0x230 |= 0x100;
    self->unk_0x11D = 0;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x114 = 2;
    self->unk_0x196 = 1;
    self->unk_0x33C = 0;
    self->unk_0x98 = 2;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053EE08;
    self->unk_0x258 = lbl_8053EE08;
    fn_800FEB78((UnkAnim*)self->mAnim, 0);
    self->unk_0x32C.x = self->mPos.x;
    self->unk_0x32C.y = self->mPos.y;
    self->unk_0x32C.z = self->mPos.z;
}
