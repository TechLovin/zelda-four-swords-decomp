// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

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

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; /* size = 0x10 */

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; /* layers 0-7 */
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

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

typedef struct UnkActor_801BC9DC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters: bits 0-4 type, 8-13 tile y, 16-21 tile x, 24-26 layer */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x194 - 0xB4];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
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
    /* 0x2B8 */ u8 unk_0x2B8[0x2C8 - 0x2B8];
    /* 0x2C8 */ UnkDirState unk_0x2C8;
} UnkActor_801BC9DC;

extern const AnimFrame* lbl_804A3E30[5];
extern const f32 lbl_8053EC00; /* 100.0f */
extern const f32 lbl_8053EC08; /* 1.0f */
extern const f32 lbl_8053EC0C; /* 0.0f */
extern const f32 lbl_8053EC3C; /* 8.0f */
extern const f32 lbl_8053EC68; /* -1.0f */

void fn_801BCD70(UnkDirState* state, u32 params);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_801BC9DC* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
UnkScene* fn_802D6A9C(void);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

/* Center of an 8x8 tile, relative to offset */
static inline f32 getTileCenter(u32 tile, f32 offset) {
    f32 pos = tile * 8;
    return lbl_8053EC3C + (pos + offset);
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();
    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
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

void fn_801BC9DC(UnkActor_801BC9DC* self) {
    u32 type;

    fn_801D0ED0(self);
    type = self->unk_0x90 & 0x1F;
    if (type >= 2) {
        self->unk_0x230 |= 0x4000;
    }
    self->unk_0x2A8 = type & 1;
    fn_801BCD70(&self->unk_0x2C8, self->unk_0x90);
    if (self->unk_0x230 & 0x4000) {
        self->unk_0x2AC = self->mLayer;
    } else {
        self->unk_0x2AC = (self->unk_0x90 >> 24) & 7;
        if (self->unk_0x2AC != 0) {
            self->unk_0x2AC += 7;
        }
    }
    if (!(self->unk_0x230 & 0x4000)) {
        f32 offsetX = lbl_8053EC0C;
        f32 offsetY = offsetX;
        s32 layer = self->unk_0x2AC;
        f32 x;
        f32 y;

        if (layer == 0) {
            const UnkBox* box = getLayerBox(layer);
            offsetX = box->left;
            offsetY = box->top;
        }
        y = ((self->unk_0x90 >> 8) & 0x3F) * 8;
        x = ((self->unk_0x90 >> 16) & 0x3F) * 8;
        Vec2f_set(&self->unk_0x2B0, lbl_8053EC3C + (x + offsetX), lbl_8053EC3C + (y + offsetY));
    }
    self->unk_0x60 = lbl_8053EC08;
    self->unk_0x64 = lbl_8053EC08;
    self->unk_0x68 = lbl_8053EC68;
    self->unk_0x6C = lbl_8053EC68;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = lbl_8053EC08;
    self->unk_0x84 = lbl_8053EC08;
    self->unk_0x88 = lbl_8053EC68;
    self->unk_0x8C = lbl_8053EC68;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x100;
    self->unk_0x194 = 1;
    if (self->unk_0x2A8 == 0) {
        self->unk_0x248 = 0;
        self->unk_0x250 = fn_801CD664(121) + 60;
        self->mPos.z = lbl_8053EC00;
    } else {
        self->unk_0x248 = 9;
        self->unk_0x250 = fn_801CD664(181) + 180;
    }
    self->unk_0x24C = 0;
    self->unk_0x254 = lbl_8053EC0C;
    self->unk_0x258 = lbl_8053EC0C;
    fn_801D2608(&self->mAnim, lbl_804A3E30, 5);
    fn_801D22DC(&self->mAnim, 0, 0, 0);
    if (isActiveState(self)) {
        self->unk_0xB0 = 0x40004;
    } else {
        self->unk_0xB0 = 0x41101;
    }
}
