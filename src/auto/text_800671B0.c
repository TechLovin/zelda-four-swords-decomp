// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma cplusplus on

typedef void (*ConstructorDestructor)(void*, int);

/* Destroys the elements built so far if a constructor throws (CodeWarrior runtime). */
class PartialArrayDestructor {
private:
    void* mArray;                /* 0x00 */
    u32 mSize;                   /* 0x04 */
    u32 mCount;                  /* 0x08 */
    ConstructorDestructor mDtor; /* 0x0C */

public:
    u32 i; /* 0x10 */

    PartialArrayDestructor(void* array, u32 size, u32 count, ConstructorDestructor dtor) {
        mArray = array;
        mSize = size;
        mCount = count;
        mDtor = dtor;
        i = count;
    }

    ~PartialArrayDestructor() {
        char* element;

        if (i < mCount && mDtor) {
            for (element = (char*)mArray + mSize * i; i > 0; i--) {
                element -= mSize;
                mDtor(element, -1);
            }
        }
    }
};

#pragma use_lmw_stmw on
#pragma optimization_level 2
extern "C" void* fn_800671B0(void* block, ConstructorDestructor ctor, ConstructorDestructor dtor, u32 size, u32 count) {
    char* ptr;

    if ((ptr = (char*)block) != NULL) {
        u32* header = (u32*)ptr;

        header[0] = size;
        header[1] = count;
        ptr += 0x10;

        if (ctor) {
            PartialArrayDestructor destructor(ptr, size, count, dtor);
            char* element;

            for (destructor.i = 0, element = ptr; destructor.i < count; destructor.i++, element += size) {
                ctor(element, 1);
            }
        }
    }
    return ptr;
}
