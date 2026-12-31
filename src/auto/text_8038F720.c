// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8038F720 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x24C - 0x94];
    /* 0x24C */ s32 unk_0x24C[4]; /* one per player */
    /* 0x25C */ u8 unk_0x25C[0x2A0 - 0x25C];
    /* 0x2A0 */ void* unk_0x2A0;
    /* 0x2A4 */ void* unk_0x2A4;
} UnkStruct_8038F720;

extern u8 lbl_804AF338[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
void fn_803037D4(s32 index, u32 value);

UnkStruct_8038F720* fn_8038F720(UnkStruct_8038F720* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804AF338;
        fn_801EE434(self->unk_0x2A0);
        fn_801EE434(self->unk_0x2A4);
        if (self->unk_0x90 != 3) {
            for (i = 0; i < 4; i++) {
                if (self->unk_0x24C[i] == 1) {
                    fn_803037D4(i, 0x12);
                    self->unk_0x24C[i] = 0;
                }
            }
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
