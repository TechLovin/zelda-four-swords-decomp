// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_802D6A9C_CC {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s32 unk_0xC;
} UnkStruct_802D6A9C_CC; // size 0x10

typedef struct UnkStruct_802D6A9C {
    /* 0x00000 */ u8 pad_0x0[0xCC];
    /* 0x000CC */ UnkStruct_802D6A9C_CC unk_0xCC;
    /* 0x000DC */ u8 pad_0xDC[0x13280 - 0xDC];
    /* 0x13280 */ Vec3f unk_0x13280;
} UnkStruct_802D6A9C;

typedef struct UnkStruct_80312358 {
    /* 0x000 */ u8 pad_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 pad_0x70[0x230 - 0x70];
    /* 0x230 */ UnkStruct_802D6A9C_CC unk_0x230;
    /* 0x240 */ Vec3f unk_0x240;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259;
    /* 0x25A */ u8 unk_0x25A;
} UnkStruct_80312358;

extern void* lbl_8053AC98;
extern const f32 lbl_805417E0; /* 8.0f */
extern const f32 lbl_805417E4;

UnkStruct_802D6A9C* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 arg3, u16 arg4);

void fn_80312358(UnkStruct_80312358* self) {
    self->unk_0x60 = lbl_805417E4;
    self->unk_0x64 = lbl_805417E4;
    self->unk_0x68 = lbl_805417E0;
    self->unk_0x6C = lbl_805417E0;
    self->unk_0x230 = fn_802D6A9C()->unk_0xCC;
    self->unk_0x240.x = self->mPos.x;
    self->unk_0x240.y = self->mPos.y;
    self->unk_0x240.z = self->mPos.z;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = -1;
    self->unk_0x258 = 0;
    self->unk_0x259 = 0;
    self->unk_0x25A = 0;
    if (fn_802D800C(fn_802D6A9C(), 0x14)) {
        UnkStruct_802D6A9C* manager = fn_802D6A9C();
        fn_802A3948(lbl_8053AC98, &manager->unk_0x13280, 0, 0, 0x7A);
    } else {
        fn_802D8050(fn_802D6A9C(), 0x15, 0, 0xFF);
    }
}
