// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

extern void* fn_8002898C(GlobalObject* object, s16 flag);
extern void dtor_80084580(void* ptr);
void* fn_80021A6C(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_8002898C(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}
