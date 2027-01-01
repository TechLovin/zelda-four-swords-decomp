// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

/* Class, slot and parameter names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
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

/* A layout pane and its movement (see fn_80402940 and fn_80402B10). */
class UnkPaneMove;

class UnkClass_80440C6C;

struct UnkStruct_803DF2B4 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ u8 unk_0x08[0x30 - 0x8];
    /* 0x30 */ UnkPaneMove* unk_0x30;
    /* 0x34 */ UnkPaneMove* unk_0x34[4];
    /* 0x44 */ UnkPaneMove* unk_0x44[4];
    /* 0x54 */ u8 unk_0x54[0x5C - 0x54];
    /* 0x5C */ UnkPaneMove* unk_0x5C;
    /* 0x60 */ u8 unk_0x60[0x84 - 0x60];
    /* 0x84 */ s32 unk_0x84;
    /* 0x88 */ u8 unk_0x88[0x8C - 0x88];
    /* 0x8C */ s32 unk_0x8C;
    /* 0x90 */ s32 unk_0x90;
    /* 0x94 */ u8 unk_0x94[0x9C - 0x94];
    /* 0x9C */ s16 mTimer;
    /* 0x9E */ u8 unk_0x9E[0xD5 - 0x9E];
    /* 0xD5 */ u8 unk_0xD5[6]; // alpha of the panes
    /* 0xDB */ u8 unk_0xDB[17];
    /* 0xEC */ u8 unk_0xEC[20];
};

struct UnkRodata_804774C8 {
    /* 0x000 */ u8 unk_0x000[0x190];
    /* 0x190 */ u64 unk_0x190[6]; // pane tags
    /* 0x1C0 */ u64 unk_0x1C0[17];
    /* 0x248 */ u64 unk_0x248[20];
};

extern "C" {
extern const UnkRodata_804774C8 lbl_804774C8;
extern UnkClass_80440C6C* lbl_8053AED8; /* the current instance */
extern const f32 lbl_80543604; /* 0.0f */
extern const f32 lbl_80543614;
extern const f32 lbl_80543618;
extern const f32 lbl_8054361C;
extern const f32 lbl_80543624;
extern const f32 lbl_8054362C;
extern const f32 lbl_80543630;

/* Move the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
u8 fn_80402B10(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
void fn_80440E0C(UnkClass_80440C6C* self, f32 rate);
}

#pragma cplusplus reset

