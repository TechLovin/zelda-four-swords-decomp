/* Functions from 0x8035BE00 to 0x8035BE24, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8035BE00 {
    /* 0x000 */ u8 pad_0x0[0x254];
    /* 0x254 */ f32 unk_0x254;
} UnkStruct_8035BE00;

extern const f32 lbl_805428E8;
extern const f32 lbl_805428EC;

void fn_8035BE00(UnkStruct_8035BE00* self) {
    if (self->unk_0x254 > lbl_805428E8) {
        self->unk_0x254 -= lbl_805428EC;
    }
}

void fn_8035BE20(void) {

}
