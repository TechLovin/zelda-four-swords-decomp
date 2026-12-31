// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Passed by value: the callee gets a pointer to the caller's copy.
typedef struct SoundID {
    s32 id;
} SoundID;

void* fn_80456334(void* self, SoundID soundID, u32 fadeTime);

void* fn_80106EB0(void* self, SoundID soundID) {
    return fn_80456334(self, soundID, 0);
}
