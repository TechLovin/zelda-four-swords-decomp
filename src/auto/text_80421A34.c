// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0xD8];
    /* 0xD8 */ s32 unk_0xD8[4]; // per player
};

struct UnkStruct_8053AB10_0x20 {
    /* 0x000 */ u8 unk_0x000[0x217];
    /* 0x217 */ u8 unk_0x217[4]; // per player
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_0x20* unk_0x20;
};

// Same object as UnkStruct_80425128 (text_80425128.c, inferred)
struct UnkScreen_80421A34 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ J2DPane* unk_0x008[4]; // screen per player
    /* 0x018 */ u8 unk_0x018[0x2C - 0x18];
    /* 0x02C */ J2DPane* unk_0x02C[4]; // screen per player
    /* 0x03C */ u8 unk_0x03C[0x118 - 0x3C];
    /* 0x118 */ f32 mFade[4]; // per player, 0 - 1
    /* 0x128 */ u8 unk_0x128[0x21C - 0x128];
    /* 0x21C */ u8 unk_0x21C[4]; // full alpha of the panes in the first four tables
    /* 0x220 */ u8 unk_0x220[0x247 - 0x220];
    /* 0x247 */ u8 unk_0x247[6]; // full alpha of the panes in the last table
    /* 0x24D */ u8 unk_0x24D[0x25D - 0x24D];
    /* 0x25D */ u8 unk_0x25D; // one bit per player: shown
};

// Constants of the original file, starting with "kk_heart_01.bti"
struct UnkRodata_8048E1B8 {
    /* 0x000 */ u8 unk_0x000[0xC68];
    /* 0xC68 */ u64 unk_0xC68[8]; // pane tags
    /* 0xCA8 */ u64 unk_0xCA8[8]; // pane tags
    /* 0xCE8 */ u64 unk_0xCE8[8]; // pane tags
    /* 0xD28 */ u64 unk_0xD28[8]; // pane tags
    /* 0xD68 */ u8 unk_0xD68[0xFA0 - 0xD68];
    /* 0xFA0 */ u64 unk_0xFA0[6]; // pane tags 'Ptk01', 'Pt01', 'Ptk02', 'Pt02', 'Ptim01', 'Ptim02'
};

extern "C" {
extern const UnkRodata_8048E1B8 lbl_8048E1B8;
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543A40; /* 0.0f */
extern const f32 lbl_80543A44; /* 0.1f */
extern const f32 lbl_80543A48; /* 0.6f */
extern const f32 lbl_80543A4C; /* 1.0f */
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma cplusplus reset
