// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 sin;
    f32 cos;
} SinCosEntry;

extern SinCosEntry lbl_8052EBC0[];

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

struct TVec2f {
    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }

    f32 x;
    f32 y;
};

class UnkActor_8020C374 {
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
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();

    /* 0x004 */ u8 unk_0x4[0x38];
    /* 0x03C */ f32 unk_0x3C; /* x velocity */
    /* 0x040 */ f32 unk_0x40; /* y velocity */
    /* 0x044 */ u8 unk_0x44[0x210];
    /* 0x254 */ f32 unk_0x254; /* speed */
    /* 0x258 */ u8 unk_0x258[0x56];
    /* 0x2AE */ s16 unk_0x2AE; /* angle */
};

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8020C374(UnkActor_8020C374* self) {
    u16 angle = self->unk_0x2AE;
    f32 y = self->unk_0x254 * lbl_8052EBC0[angle >> 5].cos;
    f32 x = self->unk_0x254 * lbl_8052EBC0[angle >> 5].sin;

    self->unk_0x3C = x;
    self->unk_0x40 = y;
    self->unkVirtual_0x84();
}
#pragma cplusplus reset
