// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor_8020F318 {
    /* 0x000 */ u8 unk_0x000[0x60];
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
    /* 0x090 */ u32 unk_0x90; /* spawn parameters: bit 0 has a target, bits 8-13 its tile y, bits 16-21 its tile x */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x194 - 0x10C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ struct {
        f32 x;
        f32 y;
    } unk_0x2A8;
} UnkActor_8020F318;

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; /* size = 0x8 */

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

extern const AnimFrame* lbl_804A5FE8[7];
extern const f32 lbl_8053FA28;
extern const f32 lbl_8053FA2C;
extern const f32 lbl_8053FA30;
extern const f32 lbl_8053FA40;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_8020F318* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

void fn_8020F318(UnkActor_8020F318* self) {
    fn_801D0ED0(self);
    if (self->unk_0x90 & 1) {
        self->unk_0x230 |= 0x2000;
        Vec2f_set((Vec2f*)&self->unk_0x2A8, lbl_8053FA40 + (f32)(((self->unk_0x90 >> 16) & 0x3F) * 8),
                  lbl_8053FA40 + (f32)(((self->unk_0x90 >> 8) & 0x3F) * 8));
    }
    self->unk_0x60 = lbl_8053FA28;
    self->unk_0x64 = lbl_8053FA28;
    self->unk_0x68 = lbl_8053FA30;
    self->unk_0x6C = lbl_8053FA30;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = lbl_8053FA28;
    self->unk_0x84 = lbl_8053FA28;
    self->unk_0x88 = lbl_8053FA30;
    self->unk_0x8C = lbl_8053FA30;
    self->unk_0xB0 = 0x50303;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x194 = 1;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = fn_801CD664(61) + 60;
    self->unk_0x254 = lbl_8053FA2C;
    self->unk_0x258 = lbl_8053FA2C;
    fn_801D2608(&self->mAnim, lbl_804A5FE8, 7);
    fn_801D22DC(&self->mAnim, 0, 0, 0);
}
