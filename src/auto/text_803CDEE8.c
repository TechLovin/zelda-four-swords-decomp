// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803CDEE8 {
    /* 0x000 */ u8 unk_0x000[0x80];
    /* 0x080 */ s32 unk_0x080;
    /* 0x084 */ u8 unk_0x084[0x110 - 0x84];
    /* 0x110 */ u8 unk_0x110; /* state */
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 unk_0x112; /* previous state */
    /* 0x113 */ u8 unk_0x113;
    /* 0x114 */ u8 unk_0x114; /* cursor */
} UnkStruct_803CDEE8;

typedef struct UnkStruct_803B950C {
    /* 0x00 */ u8 unk_0x00[0xC8];
} UnkStruct_803B950C;

typedef struct UnkBuffer_8050EC80 {
    /* 0x000 */ u8 unk_0x000[0x9C4];
} UnkBuffer_8050EC80;

/* the save data */
typedef struct UnkStruct_8050EC80 {
    /* 0x0000 */ u8 unk_0x0000[0x20];
    /* 0x0020 */ UnkStruct_803B950C mFiles[3];
    /* 0x0278 */ u8 unk_0x0278[0x280 - 0x278];
    /* 0x0280 */ UnkBuffer_8050EC80 mBuffers[3];
} UnkStruct_8050EC80;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xFF];
    /* 0xFF */ u8 unk_0xFF;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC UnkStruct_80529DEC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;
extern UnkStruct_8050EC80 lbl_8050EC80;
extern UnkStruct_80529DEC lbl_80529DEC;

u32 fn_80309C4C(void* self, s32 button, s32 arg2);
void fn_803B950C(UnkStruct_803B950C* self, void* buffer); /* resets a save file */
void fn_803C24BC(UnkStruct_803CDEE8* self);
void fn_80403680(UnkStruct_80529DEC* self);
void fn_80458880(void* self, s32 id, s32 arg2);

void fn_803CDEE8(UnkStruct_803CDEE8* self) {
    s32 i;

    if (fn_80309C4C(lbl_8053AD30, 1, 1) != 0) {
        if (self->unk_0x114 != 0) {
            self->unk_0x114--;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 2, 1) != 0) {
        if (self->unk_0x114 < 1) {
            self->unk_0x114++;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 0x100, 1) != 0) {
        if (self->unk_0x114 == 0) {
            self->unk_0x080 = 0;
            lbl_8053AAF8->unk_0xFF = 0;
            for (i = 0; i < 3; i++) {
                fn_803B950C(&lbl_8050EC80.mFiles[i], &lbl_8050EC80.mBuffers[i]);
            }
            fn_80403680(&lbl_80529DEC);
            fn_803C24BC(self);
            fn_80458880(lbl_8053AF80, 0xB, -1);
        } else {
            self->unk_0x080 = 0;
            self->unk_0x112 = self->unk_0x110;
            self->unk_0x110 = 1;
            fn_80458880(lbl_8053AF80, 0xC, -1);
        }
    }
}
