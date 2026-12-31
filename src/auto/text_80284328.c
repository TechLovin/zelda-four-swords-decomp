/* Functions from 0x80284328 to 0x8028434C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    u8 unk_0x0[0x458];
    u8 unk_0x458;
    u8 unk_0x459[0xC84 - 0x459];
    f32 unk_0xC84;
    f32 unk_0xC88;
    f32 unk_0xC8C;
    u8 unk_0xC90[0x124D - 0xC90];
    u8 unk_0x124D;
} UnkActor;

extern const f32 lbl_8054036C;

void fn_80284328(UnkActor* self) {
    self->unk_0x124D = 1;
    self->unk_0x458 = 0;
    self->unk_0xC84 = lbl_8054036C;
    self->unk_0xC88 = lbl_8054036C;
    self->unk_0xC8C = lbl_8054036C;
}
