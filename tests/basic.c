// Basic checkpoint + restore: verify loop counter rewinds correctly.
#include "testlib.h"

int main() {
    sdl_init();
    for (int i = 0; i < 6; i++) {
        tprintf("frame %d\n", i);
        sdl_frame();
    }
    sdl_quit();
    return 0;
}