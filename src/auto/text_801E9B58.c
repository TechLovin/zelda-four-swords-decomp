// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801E9B58 {
    u8 unk_0x0[0x198];
    s32 mId;    // 0x198
    u8 unk_0x19C[0x1A0 - 0x19C];
    u32 mType;  // 0x1A0, four-character code
} UnkActor_801E9B58;

extern u32 lbl_80469C78[]; // 'FIRE', 'BLZE', 'BMTY', 'NULL'
extern const f32 lbl_8053F65C; // 32.0f

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F7F58(void* manager, UnkActor_801E9B58* actor, u32* types, s32 id, f32 range);
u8 fn_801CC8E4(void* actor);
void fn_802BAA00(void* actor);

s32 fn_801E9B58(UnkActor_801E9B58* self) {
    s32 id = fn_801F7F58(fn_801F856C(), self, lbl_80469C78, self->mId, lbl_8053F65C);

    if (id >= 0 && id != self->mId) {
        void* obj = fn_801F666C(fn_801F856C(), id);
        UnkActor_801E9B58* actor = obj;

        if (actor != NULL) {
            if (fn_801CC8E4(actor)) {
                id = -1;
            } else if (actor->mType == 'FIRE') {
                fn_802BAA00(actor);
            }
        }
    }
    return id;
}
