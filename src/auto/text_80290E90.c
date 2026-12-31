// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ void* unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x3F8];
    /* 0x400 */ u8 unk_0x400;
    /* 0x401 */ u8 unk_0x401[0x8E3];
    /* 0xCE4 */ s32 unk_0xCE4;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;

u8 fn_80240670(UnkActor* actor);
void fn_80301D54(void* arg0);
void fn_8045815C(void* arg0, s32 arg1);

void fn_80290E90(UnkActor* actor) {
    if (!fn_80240670(actor)) {
        fn_80301D54(actor->unk_0x004);
    }
    actor->unk_0x400 = 0;
    if (lbl_8053AAF8->unk_0x7E == 0 && !fn_80240670(actor)) {
        if (actor->unk_0xCE4 < 8) {
            fn_8045815C(lbl_8053AF80, 0);
        } else if (actor->unk_0xCE4 == 8) {
            fn_8045815C(lbl_8053AF80, 1);
        }
    }
}
