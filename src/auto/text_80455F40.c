// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct JASTrack;

/* JSystem's JAudio2 types (names inferred from JSystem). */
class JAISound {
public:
    /* 0x0 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual JASTrack* getTrack();
};

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }
    JAISound* operator->() const { return mSound; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

struct UnkSoundState {
    /* 0x00 */ u8 unk_0x00[0x44];
    /* 0x44 */ u8 unk_0x44;
    /* 0x45 */ u8 unk_0x45;
};

extern "C" void fn_800380C4(JASTrack* track, u32 index, u16 value);

extern "C" void fn_80455F40(UnkSoundState* self, JAISoundHandle* handle) {
    if (handle != 0 && handle->isSoundAttached()) {
        JASTrack* track = (*handle)->getTrack();

        if (self->unk_0x44 == 1) {
            fn_800380C4(track, 10, 1);
            switch (self->unk_0x45) {
            case 2:
                fn_800380C4(track, 9, 120);
                fn_800380C4(track, 11, 0);
                break;
            case 3:
                fn_800380C4(track, 11, 1);
                fn_800380C4(track, 9, 60);
                break;
            case 1:
            default:
                fn_800380C4(track, 9, 0);
                fn_800380C4(track, 11, 0);
                break;
            }
        } else {
            fn_800380C4(track, 10, 0);
            switch (self->unk_0x45) {
            case 2:
                fn_800380C4(track, 9, 120);
                fn_800380C4(track, 11, 0);
                break;
            case 3:
                fn_800380C4(track, 11, 1);
                fn_800380C4(track, 9, 60);
                break;
            case 1:
            default:
                fn_800380C4(track, 9, 0);
                fn_800380C4(track, 11, 0);
                break;
            }
        }
    }
}
