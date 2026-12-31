/* Functions from 0x80204834 to 0x802048F4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_80204834 {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_80204834;

typedef struct UnkStruct_80204834 {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ UnkActor_80204834* unk_0x4[10][2];
} UnkStruct_80204834;

void fn_80204834(UnkStruct_80204834* self) {
    int i;
    int j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 2; j++) {
            if (self->unk_0x4[i][j] != NULL) {
                self->unk_0x4[i][j]->unk_0x11C = 0;
            }
        }
    }
}
