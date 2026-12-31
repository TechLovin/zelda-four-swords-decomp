/* Functions from 0x8015945C to 0x80159484, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkColorObj {
    /* 0x0 */ u8 unk_0x0[4];
    /* 0x4 */ u8 r;
    /* 0x5 */ u8 g;
    /* 0x6 */ u8 b;
    /* 0x7 */ u8 a;
    /* 0x8 */ u8 unk_0x8[4];
    /* 0xC */ u8 unk_0xC;
    /* 0xD */ u8 unk_0xD;
    /* 0xE */ u8 unk_0xE;
} UnkColorObj;

void fn_8015945C(UnkColorObj* obj) {
    obj->r = 0xFF;
    obj->g = 0xFF;
    obj->b = 0xFF;
    obj->a = 0;
    obj->unk_0xC = 0xFF;
    obj->unk_0xD = 0;
    obj->unk_0xE = 0xFF;
}
