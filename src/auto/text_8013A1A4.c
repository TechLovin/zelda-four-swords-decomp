// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8013A1A4_0C UnkStruct_8013A1A4_0C;

typedef struct UnkStruct_8013A1A4_0C_vtable {
    /* 0x00 */ void* unk_0x00[3];
    /* 0x0C */ void (*unk_0x0C)(UnkStruct_8013A1A4_0C* self);
} UnkStruct_8013A1A4_0C_vtable;

struct UnkStruct_8013A1A4_0C {
    /* 0x00 */ const UnkStruct_8013A1A4_0C_vtable* vtable;
};

typedef struct UnkStruct_8013A1A4 {
    /* 0x00 */ u8 pad_0x00[0x8];
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ UnkStruct_8013A1A4_0C* unk_0x0C;
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ void* unk_0x14;
    /* 0x18 */ void* unk_0x18;
    /* 0x1C */ void* unk_0x1C;
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ u8 pad_0x28[0xC];
    /* 0x34 */ s32 unk_0x34;
} UnkStruct_8013A1A4;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0x1F4];
    /* 0x1F4 */ s16 unk_0x1F4;
    /* 0x1F6 */ s16 unk_0x1F6;
    /* 0x1F8 */ s16 unk_0x1F8;
    /* 0x1FA */ s16 unk_0x1FA;
    /* 0x1FC */ u8 pad_0x1FC[0x44];
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 pad_0x241[0xE];
    /* 0x24F */ u8 unk_0x24F;
    /* 0x250 */ u8 pad_0x250[0x3];
    /* 0x253 */ u8 unk_0x253;
    /* 0x254 */ u8 pad_0x254[0x100];
} UnkStruct_80529DEC; // size 0x354

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u8 lbl_8053ACD0;

void fn_8016EDB0(void* self);
void fn_801F8E4C(void* self);
void fn_8023F088(void);
void fn_8023F78C(void);
void fn_8023F728(void);
void fn_802A3D80(void* self);
void fn_8043EDF8(void* self);
void fn_80439AB0(void* self);
void fn_8037AFC0(void* self);
void fn_8019169C(void* self);
void fn_8038D870(void);
u8 fn_803B8C90(void);
