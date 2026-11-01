// Verify that file content and offset are correctly restored
#include <assert.h>
#include <fcntl.h>
#include <unistd.h>
#include "testlib.h"

static void print_fd_info(int fd) {
    off_t offset = lseek(fd, 0, SEEK_CUR);
    tprintf("fd offset: %ld\n", offset);

    char buf[11];
    lseek(fd, 0, SEEK_SET);
    assert(read(fd, buf, 10) == 10);
    buf[10] = '\0';
    lseek(fd, offset, SEEK_SET);
    tprintf("fd content: %s\n", buf);
}

int main() {
    int fd = open("/tmp/libtas-fd-content", O_RDWR | O_CREAT, 0644);
    assert(fd >= 0);
    assert(write(fd, "0123456789", 10) == 10);
    assert(lseek(fd, 3, SEEK_SET) == 3);

    sdl_init();

    sdl_frame();
    sdl_frame(); /* State saved here */

    print_fd_info(fd);

    sdl_frame();

    lseek(fd, 0, SEEK_SET);
    assert(write(fd, "9876543210", 10) == 10);
    assert(lseek(fd, 5, SEEK_SET) == 5);

    print_fd_info(fd);

    sdl_frame(); /* State loaded here */

    sdl_quit();
    return 0;
}
