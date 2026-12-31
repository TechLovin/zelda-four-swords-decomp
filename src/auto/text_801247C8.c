// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801247C8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ u8 unk_0x230[0x100]; /* starts with an AnimPlayer, built by fn_801D267C */
    /* 0x330 */ u8 unk_0x330;
    /* 0x331 */ u8 unk_0x331;
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 unk_0x333;
    /* 0x334 */ u8 unk_0x334;
    /* 0x335 */ u8 unk_0x335;
    /* 0x336 */ s16 unk_0x336;
    /* 0x338 */ s32 unk_0x338;
    /* 0x33C */ s32 unk_0x33C;
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ s32 unk_0x344;
    /* 0x348 */ s32 unk_0x348;
    /* 0x34C */ s32 unk_0x34C;
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358;
    /* 0x35C */ s32 unk_0x35C;
    /* 0x360 */ s32 count;
    /* 0x364 */ s32 ids[4]; /* actor ids */
    /* 0x374 */ s32 unk_0x374; /* frames until the direction changes */
    /* 0x378 */ s32 unk_0x378;
    /* 0x37C */ f32 unk_0x37C;
    /* 0x380 */ f32 unk_0x380;
    /* 0x384 */ char fileName[0x40];
} UnkActor_801247C8;

extern void* lbl_8049E0C8[]; /* vtable */
extern const f32 lbl_8053C9B4;
extern const f32 lbl_8053C9F8;

char* fn_8006D9C0(char* dst, const char* src); /* strcpy */
void* fn_801D267C(void* self);
void* fn_801F5AE0(void* self); /* base constructor */

UnkActor_801247C8* fn_801247C8(UnkActor_801247C8* self, const char* fileName, s32 arg2, s32 arg3) {
    s32 i;

    fn_801F5AE0(self);
    self->vtable = lbl_8049E0C8;
    fn_801D267C(self->unk_0x230);
    self->unk_0x330 = 1;
    self->unk_0x331 = 1;
    self->unk_0x332 = arg3;
    self->unk_0x333 = 0;
    self->unk_0x334 = 0;
    self->unk_0x335 = 0;
    self->unk_0x336 = 0;
    self->unk_0x338 = arg2;
    self->unk_0x33C = 0;
    self->unk_0x340 = 0;
    self->unk_0x344 = -1;
    self->unk_0x348 = -1;
    self->unk_0x34C = -1;
    self->unk_0x350 = 0;
    self->unk_0x354 = 0;
    self->unk_0x358 = 0;
    self->count = 1;
    self->unk_0x374 = -1;
    self->unk_0x378 = 0;
    self->unk_0x37C = lbl_8053C9F8;
    self->unk_0x380 = lbl_8053C9B4;
    for (i = 0; i < 4; i++) {
        self->ids[i] = -1;
    }
    fn_8006D9C0(self->fileName, fileName);
    return self;
}
