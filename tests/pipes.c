// Check restoration of pipe buffered data progression.
#include <assert.h>
#include <unistd.h>

#include "testlib.h"

int main() {
    int pfd[2];
    assert(pipe(pfd) == 0);

    assert(write(pfd[1], "abc", 3) == 3);

    sdl_init();

    sdl_frame();
    sdl_frame(); /* State saved here */

    char buf[4] = {0};
    assert(read(pfd[0], buf, 3) == 3);
    tprintf("pipe after save: %s\n", buf);

    sdl_frame();

    assert(write(pfd[1], "XYZ", 3) == 3);
    tprintf("pipe write: XYZ\n");

    sdl_frame(); /* State loaded here */
    sdl_quit();
    close(pfd[0]);
    close(pfd[1]);
    return 0;
}
