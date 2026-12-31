// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80105BEC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2F4]; /* starts with the base class, built by fn_801F5AE0 */
    /* 0x2F8 */ s32 unk_0x2F8;
    /* 0x2FC */ s32 unk_0x2FC;
    /* 0x300 */ s32 unk_0x300;
    /* 0x304 */ s32 unk_0x304;
    /* 0x308 */ u8 unk_0x308[16];
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ u8 unk_0x324;
    /* 0x325 */ u8 unk_0x325;
    /* 0x326 */ u8 unk_0x326;
    /* 0x327 */ u8 unk_0x327;
    /* 0x328 */ u8 unk_0x328;
    /* 0x329 */ u8 unk_0x329;
    /* 0x32A */ u8 unk_0x32A;
    /* 0x32B */ u8 unk_0x32B;
    /* 0x32C */ u8 unk_0x32C;
    /* 0x32D */ u8 unk_0x32D;
    /* 0x32E */ u8 unk_0x32E;
    /* 0x330 */ s32 unk_0x330;
    /* 0x334 */ u8 unk_0x334;
    /* 0x335 */ u8 unk_0x335;
    /* 0x336 */ u8 unk_0x336;
    /* 0x338 */ s32 unk_0x338;
    /* 0x33C */ s32 unk_0x33C;
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ f32 unk_0x344;
    /* 0x348 */ f32 unk_0x348;
    /* 0x34C */ f32 unk_0x34C;
    /* 0x350 */ f32 unk_0x350;
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358;
    /* 0x35C */ s32 unk_0x35C;
    /* 0x360 */ s32 unk_0x360;
    /* 0x364 */ s32 unk_0x364;
    /* 0x368 */ s32 unk_0x368;
    /* 0x36C */ s32 unk_0x36C;
    /* 0x370 */ s32 unk_0x370;
    /* 0x374 */ u8 unk_0x374[0x38]; /* AnimPlayer, constructed by fn_801D267C */
} UnkActor_80105BEC;

extern u8 lbl_8049CBE0[];      /* vtable */
extern const f32 lbl_8053C228; /* 0.0f */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

/* Same as UnkActor_8010673C_reset in text_8010673C.c */
static inline void UnkActor_80105BEC_reset(UnkActor_80105BEC* self) {
    u8 i;

    for (i = 0; i < 16; i++) {
        self->unk_0x308[i] = i;
    }
    self->unk_0x318 = -1;
    self->unk_0x31C = 0;
    self->unk_0x320 = 0;
    self->unk_0x324 = 0;
    self->unk_0x325 = 0;
    self->unk_0x326 = 0;
    self->unk_0x327 = 1;
    self->unk_0x328 = 1;
    self->unk_0x329 = 0;
    self->unk_0x32A = 0;
    self->unk_0x32B = 0;
    self->unk_0x32C = 0;
    self->unk_0x32D = 0;
    self->unk_0x32E = 1;
    self->unk_0x330 = 3;
    self->unk_0x334 = 1;
    self->unk_0x335 = 0;
    self->unk_0x336 = 0;
    self->unk_0x338 = -1;
    self->unk_0x33C = 0;
    self->unk_0x340 = 2;
    self->unk_0x344 = lbl_8053C228;
    self->unk_0x348 = lbl_8053C228;
    self->unk_0x34C = lbl_8053C228;
    self->unk_0x350 = lbl_8053C228;
    self->unk_0x354 = 0;
    self->unk_0x358 = 0;
    self->unk_0x35C = -1;
    self->unk_0x360 = 0;
    self->unk_0x364 = 0;
    self->unk_0x368 = 0;
    self->unk_0x36C = 0;
    self->unk_0x370 = 0;
}

UnkActor_80105BEC* fn_80105BEC(UnkActor_80105BEC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049CBE0;
    self->unk_0x318 = -1;
    self->unk_0x31C = -1;
    UnkActor_80105BEC_reset(self);
    fn_801D267C(self->unk_0x374);
    self->unk_0x2F8 = 0;
    self->unk_0x2FC = 0;
    self->unk_0x300 = 0;
    self->unk_0x304 = 0;
    return self;
}
