// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;
typedef struct UnkActor_801BB1AC UnkActor_801BB1AC;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkActorVtbl_801BB1AC {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ void (*unk_0xA4)(UnkActor_801BB1AC* self);
} UnkActorVtbl_801BB1AC;

struct UnkActor_801BB1AC {
    /* 0x000 */ UnkActorVtbl_801BB1AC* vtbl;
    /* 0x004 */ u8 unk_0x004[0x54 - 0x4];
    /* 0x054 */ Vec3f unk_0x54;
    /* 0x060 */ Rect unk_0x60;
    /* 0x070 */ Rect unk_0x70;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x1A0 - 0xB4];
    /* 0x1A0 */ u32 unk_0x1A0; /* four-character code */
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
};

extern const AnimFrame* lbl_804A3D68[5];
extern const f32 lbl_8053EBAC;
extern const f32 lbl_8053EBB0;
extern const f32 lbl_8053EBC8;
extern const f32 lbl_8053EBE4;
extern const f32 lbl_8053EBE8;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0E58(UnkActor_801BB1AC* self);
void fn_801D0ED0(UnkActor_801BB1AC* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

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

static inline u32 clampU32(u32 value, u32 min, u32 max) {
    if (value > max) {
        return max;
    } else if (value < min) {
        return min;
    }
    return value;
}

void fn_801BB1AC(UnkActor_801BB1AC* self) {
    fn_801D0ED0(self);
    fn_801D0E58(self);
    self->unk_0x98 = 2;
    Rect_set(&self->unk_0x60, lbl_8053EBB0, lbl_8053EBB0, lbl_8053EBC8, lbl_8053EBC8);
    Rect_copy(&self->unk_0x70, &self->unk_0x60);
    self->unk_0x80 = lbl_8053EBE4;
    self->unk_0x84 = lbl_8053EBE4;
    self->unk_0x88 = lbl_8053EBE8;
    self->unk_0x8C = lbl_8053EBE8;
    if (self->unk_0x1A0 == 'LTZR') {
        self->unk_0xB0 = 0;
    } else {
        self->unk_0xB0 = 0x10101;
    }
    self->unk_0x230 |= 0x100;
    Vec3f_set(&self->unk_0x54, lbl_8053EBAC, lbl_8053EBAC, lbl_8053EBAC);
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = fn_801CD664(121) + 60;
    self->unk_0x254 = lbl_8053EBAC;
    self->unk_0x258 = lbl_8053EBAC;
    fn_801D2608(&self->mAnim, lbl_804A3D68, 5);
    fn_801D22DC(&self->mAnim, 0, 2, 0);
    fn_801D1D60(&self->mAnim);
    self->unk_0x90 = clampU32(self->unk_0x90, 0, 15);
}
