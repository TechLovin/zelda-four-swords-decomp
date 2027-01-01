// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; /* size = 0x8 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkDirState {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 dirs[3];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 index;
    /* 0x20 */ s32 dir;
    /* 0x24 */ s32 unk_0x24;
} UnkDirState; /* size = 0x28 */

/* Same object as in text_801BC9DC.c */
typedef struct UnkActor_801BC9DC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ s32 mHomeLayer;
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f mHomePos;
    /* 0x030 */ u8 unk_0x030[0x60 - 0x30];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ u8 unk_0x080[0x98 - 0x80];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC; /* target layer */
    /* 0x2B0 */ Vec2f unk_0x2B0; /* target position */
    /* 0x2B8 */ s32 unk_0x2B8; /* index for fn_8023E604, -1: none */
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ UnkDirState unk_0x2C8;
} UnkActor_801BC9DC;

extern const f32 lbl_8053EC00; /* 100.0f */
extern const f32 lbl_8053EC08; /* 1.0f */
extern const f32 lbl_8053EC0C; /* 0.0f */
extern const f32 lbl_8053EC3C; /* 8.0f */
extern const f32 lbl_8053EC44; /* -12.0f */
extern const f32 lbl_8053EC48; /* -14.0f */
extern const f32 lbl_8053EC4C; /* 12.0f */
extern const f32 lbl_8053EC68; /* -1.0f */
extern const f32 lbl_8053EC6C; /* 0.4f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
Vec3f* fn_8023E604(s32 index);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void setBox(UnkActor_801BC9DC* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->unk_0x60 = left;
    self->unk_0x64 = top;
    self->unk_0x68 = right;
    self->unk_0x6C = bottom;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
}

static inline void UnkDirState_reset(UnkDirState* self) {
    self->index = 0;
    self->dir = self->dirs[self->index];
    self->unk_0x24 = 0;
}

static inline u8 isState6To8(const UnkActor_801BC9DC* self) {
    u8 result = FALSE;

    switch (self->unk_0x248) {
        case 6:
        case 7:
        case 8:
            result = TRUE;
            break;
    }
    return result;
}

static inline u8 isActiveState(const UnkActor_801BC9DC* self) {
    u8 result = FALSE;

    switch (self->unk_0x248) {
        case 4:
        case 6:
        case 7:
        case 8:
            result = TRUE;
            break;
        case 5:
            break;
    }
    return result;
}

void fn_801BC554(UnkActor_801BC9DC* self, s32 state) {
    switch (state) {
        case 0:
            self->unk_0x230 &= ~0x2000;
            self->unk_0x2B8 = -1;
            self->unk_0x2BC = 0;
            setBox(self, lbl_8053EC08, lbl_8053EC08, lbl_8053EC68, lbl_8053EC68);
            self->unk_0x98 = 2;
            self->unk_0x250 = fn_801CD664(121) + 60;
            Vec3f_set(&self->mPos, self->mHomePos.x, self->mHomePos.y, lbl_8053EC00);
            self->mLayer = self->mHomeLayer;
            break;
        case 1:
            self->unk_0x2BC = 0;
            setBox(self, lbl_8053EC44, lbl_8053EC48, lbl_8053EC4C, lbl_8053EC3C);
            fn_801D22DC(&self->mAnim, 0, 0, 0);
            if (self->unk_0x248 != 5) {
                Vec3f_set(&self->mPos, self->mHomePos.x, self->mHomePos.y, lbl_8053EC00);
                self->mLayer = self->mHomeLayer;
            }
            break;
        case 3:
            self->unk_0x2BC = 0;
            setBox(self, lbl_8053EC44, lbl_8053EC48, lbl_8053EC4C, lbl_8053EC3C);
            fn_801D22DC(&self->mAnim, 2, 0, 0);
            break;
        case 4:
        case 6:
        case 7:
        case 8:
            self->unk_0x230 |= 0x2000;
            self->unk_0x2BC = 0;
            setBox(self, lbl_8053EC44, lbl_8053EC48, lbl_8053EC4C, lbl_8053EC3C);
            fn_801D22DC(&self->mAnim, 1, 0, 0);
            if (state == 4 && (self->unk_0x230 & 0x4000)) {
                Vec3f* target = fn_8023E604(self->unk_0x2B8);
                self->unk_0x2B0.x = target->x;
                self->unk_0x2B0.y = target->y;
            }
            break;
        case 5:
            self->unk_0x2B8 = -1;
            self->unk_0x2BC = 0;
            setBox(self, lbl_8053EC44, lbl_8053EC48, lbl_8053EC4C, lbl_8053EC3C);
            fn_801D22DC(&self->mAnim, 0, 0, 0);
            break;
        case 9:
            self->unk_0x230 &= ~0x2000;
            self->unk_0x2B8 = -1;
            self->unk_0x2BC = 0;
            setBox(self, lbl_8053EC08, lbl_8053EC08, lbl_8053EC68, lbl_8053EC68);
            self->unk_0x98 = 2;
            self->unk_0x250 = fn_801CD664(181) + 180;
            self->unk_0x254 = lbl_8053EC0C;
            self->unk_0x258 = lbl_8053EC0C;
            self->mPos.x = self->mHomePos.x;
            self->mPos.y = self->mHomePos.y;
            self->mPos.z = self->mHomePos.z;
            self->mLayer = self->mHomeLayer;
            break;
        case 10:
            self->unk_0x230 &= ~0x2000;
            self->unk_0x2B8 = -1;
            self->unk_0x2BC = 0;
            setBox(self, lbl_8053EC44, lbl_8053EC48, lbl_8053EC4C, lbl_8053EC3C);
            self->unk_0x254 = lbl_8053EC6C;
            self->unk_0x258 = lbl_8053EC6C;
            UnkDirState_reset(&self->unk_0x2C8);
            fn_801D22A0(&self->mAnim, 4, 2);
            break;
    }
    self->unk_0x24C = 0;
    self->unk_0x248 = state;
    if (!isState6To8(self)) {
        self->unk_0x2C0 = 0;
    }
    if (isActiveState(self)) {
        self->unk_0xB0 = 0x40004;
    } else {
        self->unk_0xB0 = 0x41101;
    }
}
