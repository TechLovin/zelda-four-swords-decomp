// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual s32 unkVirtual_0x5C(s32 arg0);

    /* 0x004 */ u8 pad_0x4[0x1A0 - 0x4];
    /* 0x1A0 */ u32 mActorType; /* four characters, e.g. 'FAZR' */
    /* 0x1A4 */ u8 pad_0x1A4[0x334 - 0x1A4];
    /* 0x334 */ u8 unk_0x334;
};

/* list of actor ids */
typedef struct UnkObject_804BE514 {
    /* 0x00 */ s32 mCount;
} UnkObject_804BE514;

extern "C" {
UnkObject_804BE514* fn_80131F0C(void);
UnkActor* fn_80131E30(UnkObject_804BE514* self, s32 index);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

extern s32 lbl_80539F30; /* actor id, -1 when there is none */
}
