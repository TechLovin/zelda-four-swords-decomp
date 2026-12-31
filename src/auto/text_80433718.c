// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene {
    /* 0x00000 */ u8 pad_0x0[0x131DC];
    /* 0x131DC */ u16 unk_0x131DC;
} UnkScene;

typedef struct UnkStruct_80433718 {
    /* 0x00 */ u8 pad_0x0[0x9E];
    /* 0x9E */ u16 unk_0x9E;
    /* 0xA0 */ u16 unk_0xA0;
    /* 0xA2 */ u8 pad_0xA2[2];
    /* 0xA4 */ u8 unk_0xA4;
} UnkStruct_80433718;

UnkScene* fn_802D6A9C(void);
void fn_802D7870(UnkScene* scene, u16 arg1);

static inline u16 UnkScene_getUnk131DC(const UnkScene* scene) {
    return scene->unk_0x131DC;
}

void fn_80433718(UnkStruct_80433718* self) {
    if (self->unk_0xA0 != UnkScene_getUnk131DC(fn_802D6A9C())) {
        self->unk_0xA0 = UnkScene_getUnk131DC(fn_802D6A9C());
        self->unk_0x9E = UnkScene_getUnk131DC(fn_802D6A9C());
        if (self->unk_0x9E & 0x8000) {
            self->unk_0xA4 = 1;
            self->unk_0x9E &= 0x7FFF;
            fn_802D7870(fn_802D6A9C(), self->unk_0x9E);
        } else {
            self->unk_0xA4 = 0;
        }
    }
}
