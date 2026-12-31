/* Functions from 0x801F4704 to 0x801F471C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801F4710 {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ u32 unk_0x90;
} UnkStruct_801F4710;

void fn_801F4704(void) {

}

void fn_801F4708(void) {

}

void fn_801F470C(void) {

}

u32 fn_801F4710(UnkStruct_801F4710* arg0) {
    return arg0->unk_0x90 >> 27;
}

