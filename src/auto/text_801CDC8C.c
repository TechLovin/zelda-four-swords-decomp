// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
JAUSoundObject* fn_801F1184(void* self);
void fn_8003F37C(JAUSoundObject* self, JAISoundID id, u32 fadeCount);
}

extern "C" void fn_801CDC8C(void* self, u32 soundId) {
    JAUSoundObject* soundObject = fn_801F1184(self);
    if (soundObject != NULL) {
        fn_8003F37C(soundObject, soundId, 0);
    }
}
#pragma cplusplus reset
