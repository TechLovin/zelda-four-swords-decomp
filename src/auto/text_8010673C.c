// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8010673C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[16];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254;
    /* 0x255 */ u8 unk_0x255;
    /* 0x256 */ u8 unk_0x256;
    /* 0x257 */ u8 unk_0x257;
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259;
    /* 0x25A */ u8 unk_0x25A;
    /* 0x25B */ u8 unk_0x25B;
    /* 0x25C */ u8 unk_0x25C;
    /* 0x25D */ u8 unk_0x25D;
    /* 0x25E */ u8 unk_0x25E;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264;
    /* 0x265 */ u8 unk_0x265;
    /* 0x266 */ u8 unk_0x266;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 unk_0x274[0xC]; /* not set here */
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ s32 unk_0x2A4;
} UnkActor_8010673C;

extern void* lbl_8049CC40[]; /* vtable */
extern const f32 lbl_8053C294;
extern const f32 lbl_8053C298;

void* fn_801F5AE0(void* self); /* base constructor */

static inline void UnkActor_8010673C_reset(UnkActor_8010673C* self) {
    u8 i;

    for (i = 0; i < 16; i++) {
        self->unk_0x238[i] = i;
    }
    self->unk_0x248 = -1;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x255 = 0;
    self->unk_0x256 = 0;
    self->unk_0x257 = 1;
    self->unk_0x258 = 1;
    self->unk_0x259 = 0;
    self->unk_0x25A = 0;
    self->unk_0x25B = 0;
    self->unk_0x25C = 0;
    self->unk_0x25D = 0;
    self->unk_0x25E = 1;
    self->unk_0x260 = 3;
    self->unk_0x264 = 1;
    self->unk_0x265 = 0;
    self->unk_0x266 = 0;
    self->unk_0x268 = -1;
    self->unk_0x26C = 0;
    self->unk_0x270 = 2;
    self->unk_0x280 = lbl_8053C294;
    self->unk_0x284 = lbl_8053C294;
    self->unk_0x288 = lbl_8053C298;
    self->unk_0x28C = lbl_8053C298;
    self->unk_0x290 = 0;
    self->unk_0x294 = 0;
    self->unk_0x298 = 0;
    self->unk_0x29C = 0;
    self->unk_0x2A0 = 0;
    self->unk_0x2A4 = 0;
}

UnkActor_8010673C* fn_8010673C(UnkActor_8010673C* self) {
    u8 i;

    fn_801F5AE0(self);
    self->vtable = lbl_8049CC40;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x248 = -1;
    self->unk_0x24C = -1;
    for (i = 0; i < 16; i++) {
        self->unk_0x238[i] = i;
    }
    self->unk_0x248 = -1;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x255 = 0;
    self->unk_0x256 = 0;
    self->unk_0x257 = 1;
    self->unk_0x258 = 1;
    self->unk_0x259 = 0;
    self->unk_0x25A = 0;
    self->unk_0x25B = 0;
    self->unk_0x25C = 0;
    self->unk_0x25D = 0;
    self->unk_0x25E = 1;
    self->unk_0x260 = 3;
    self->unk_0x264 = 1;
    self->unk_0x265 = 0;
    self->unk_0x266 = 0;
    self->unk_0x268 = -1;
    self->unk_0x26C = 0;
    self->unk_0x270 = 2;
    self->unk_0x280 = lbl_8053C294;
    self->unk_0x284 = lbl_8053C294;
    self->unk_0x288 = lbl_8053C298;
    self->unk_0x28C = lbl_8053C298;
    self->unk_0x290 = 0;
    self->unk_0x294 = 0;
    self->unk_0x298 = 0;
    self->unk_0x29C = 0;
    self->unk_0x2A0 = 0;
    self->unk_0x2A4 = 0;
    return self;
}
