/* Functions from 0x8011AAB0 to 0x8011AAD0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8011AAB0 {
    /* 0x000 */ u8 unk_0x0[0x234];
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_8011AAB0;

BOOL fn_8011AAB0(UnkStruct_8011AAB0* self) {
    return self->unk_0x234 != 3;
}

s32 fn_8011AAC8(UnkStruct_8011AAB0* self) {
    return self->unk_0x234;
}
