/* Functions from 0x8024C35C to 0x8024C378, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x3B4];
    /* 0x03B4 */ s32 unk_0x3B4;
} UnkActor;

BOOL fn_8024C35C(UnkActor* actor) {
    return actor->unk_0x3B4 >= 8;
}
