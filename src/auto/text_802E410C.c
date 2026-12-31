// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802E410C {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234; /* index into lbl_8046F0B8 */
    /* 0x238 */ s32 unk_0x238; /* index into lbl_805411F8 */
    /* 0x23C */ u8 unk_0x23C;
} UnkStruct_802E410C;

/* Type names follow JSystem and text_8003EE14.c */
#pragma cplusplus on
struct JAUSoundObject;

class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x00 */ u32 mId;
}; // size 0x4

extern "C" {
extern const u32 lbl_8046F0B8[4]; /* sound IDs */
extern const u8 lbl_805411F8[4];

JAUSoundObject* fn_801F1184(void* self);
void fn_804561D8(JAUSoundObject* self, JAISoundID id, u8 arg2, s32 arg3, u8 arg4);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802E410C(UnkStruct_802E410C* self) {
    JAUSoundObject* soundObject = fn_801F1184(self);
    fn_804561D8(soundObject, lbl_8046F0B8[self->unk_0x234], lbl_805411F8[self->unk_0x238], 0, self->unk_0x23C);
}
#pragma cplusplus reset
