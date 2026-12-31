// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on
class UnkPlayer;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

extern "C" {
extern const u8 lbl_804A6F28[]; /* UnkPlayerManager vtable */
extern void* lbl_8053AF80;

void fn_8003B2CC(void);                                                      /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void fn_80255B28(UnkPlayer* self, s32 index);
void fn_8045815C(void* arg0, s32 arg1);
}

class UnkPlayer {
public:
    UnkPlayer(s32 index) { fn_80255B28(this, index); }

    /* 0x0000 */ u8 unk_0x0000[0x13BC];
}; // size 0x13BC

struct UnkPlayerManager {
    /* 0x00 */ const void* vtable;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
    /* 0x14 */ Vec3 unk_0x14[4];
    /* 0x44 */ u8 unk_0x44[0x24];
    /* 0x68 */ s32 unk_0x68;
    /* 0x6C */ u8 unk_0x6C;
    /* 0x6D */ u8 unk_0x6D;
    /* 0x6E */ u8 unk_0x6E;
    /* 0x6F */ u8 unk_0x6F;
    /* 0x70 */ u8 unk_0x70;
    /* 0x71 */ u8 unk_0x71;
    /* 0x72 */ u8 unk_0x72;
    /* 0x73 */ u8 unk_0x73;
};

extern "C" UnkPlayerManager* lbl_8053AC90; /* the instance */
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkPlayerManager* fn_8023F8B0(UnkPlayerManager* self) {
    self->vtable = lbl_804A6F28;
    fn_80066FFC(self->unk_0x14, (void*)fn_8003B2CC, 0, sizeof(Vec3), 4);
    lbl_8053AC90 = self;

    for (s32 i = 0; i < 4; i++) {
        self->unk_0x4[i] = new UnkPlayer(i);
    }

    self->unk_0x68 = 0;
    self->unk_0x6C = 0;
    self->unk_0x6D = 0;
    self->unk_0x6E = 0;
    self->unk_0x6F = 0;
    self->unk_0x70 = 0;
    self->unk_0x71 = 0;
    self->unk_0x72 = 0;
    self->unk_0x73 = 0;
    fn_8045815C(lbl_8053AF80, 0);
    return self;
}
#pragma cplusplus reset
