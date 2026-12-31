// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkList_801DAEAC {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 mEntries[30];
    /* 0x80 */ s32 mCount;
    /* 0x84 */ s16 unk_0x84;
} UnkList_801DAEAC; // size 0x88

typedef struct UnkActor_801DC89C {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x196 - 0x118];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197;
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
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
} UnkActor_801DC89C;

extern const AnimFrame* lbl_8053A150[2];
extern const f32 lbl_8053F340;
extern const f32 lbl_8053F344;
extern const f32 lbl_8053F35C;
extern const f32 lbl_8053F368;
extern const f32 lbl_8053F36C;
extern const f32 lbl_8053F370;

void fn_801D0ED0(UnkActor_801DC89C* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
UnkList_801DAEAC* fn_801DAC6C(void);
void fn_801DAF3C(UnkList_801DAEAC* self, s32 value);

void fn_801DC89C(UnkActor_801DC89C* self) {
    fn_801D0ED0(self);
    self->unk_0x60 = lbl_8053F368;
    self->unk_0x64 = lbl_8053F36C;
    self->unk_0x68 = lbl_8053F370;
    self->unk_0x6C = lbl_8053F370;
    self->unk_0x80 = lbl_8053F340;
    self->unk_0x84 = lbl_8053F340;
    self->unk_0x88 = lbl_8053F35C;
    self->unk_0x8C = lbl_8053F35C;
    self->unk_0xB0 = 0x40004;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x2A0;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x114 = 2;
    self->unk_0x196 = 1;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F344;
    self->unk_0x258 = lbl_8053F344;
    fn_801D2608(&self->mAnim, lbl_8053A150, 2);
    fn_801D22DC(&self->mAnim, 0, 2, 0);
    fn_801D1D60(&self->mAnim);
    fn_801DAF3C(fn_801DAC6C(), self->unk_0x198);
}
