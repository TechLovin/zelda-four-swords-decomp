/* Functions from 0x80158B3C to 0x80158B5C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkColorObj {
    /* 0x0 */ u8 unk_0x0[4];
    /* 0x4 */ u8 r;
    /* 0x5 */ u8 g;
    /* 0x6 */ u8 b;
    /* 0x7 */ u8 a;
    /* 0x8 */ u8 unk_0x8[4];
    /* 0xC */ u8 unk_0xC;
} UnkColorObj;

void fn_80158B3C(UnkColorObj* obj) {
    obj->r = 0xFF;
    obj->g = 0xFF;
    obj->b = 0xFF;
    obj->a = 0;
    obj->unk_0xC = 0xFF;
}
