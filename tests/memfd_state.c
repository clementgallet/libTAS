// Check restoration of memfd file contents and offsets.
#define _GNU_SOURCE
#include <assert.h>
#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

#include "testlib.h"

#ifndef MFD_CLOEXEC
#define MFD_CLOEXEC 0x0001U
#endif

static int make_memfd(const char *name) {
#ifdef SYS_memfd_create
    return syscall(SYS_memfd_create, name, MFD_CLOEXEC);
#else
    (void)name;
    return -1;
#endif
}

int main() {
    int fd = make_memfd("libtas-memfd-test");
    assert(fd >= 0);

    const char *initial = "0123456789";
    assert(write(fd, initial, 10) == 10);
    assert(lseek(fd, 0, SEEK_SET) == 0);

    sdl_init();

    char buf[11];

    sdl_frame();

    assert(lseek(fd, 0, SEEK_SET) == 0);
    assert(read(fd, buf, 10) == 10);
    buf[10] = '\0';
    tprintf("saved memfd: %s\n", buf);

    sdl_frame(); /* State saved here */

    assert(lseek(fd, 0, SEEK_SET) == 0);
    assert(read(fd, buf, 10) == 10);
    buf[10] = '\0';
    tprintf("after save memfd: %s\n", buf);

    sdl_frame();

    assert(lseek(fd, 3, SEEK_SET) == 3);
    assert(write(fd, "AA", 2) == 2);
    assert(lseek(fd, 0, SEEK_SET) == 0);
    assert(read(fd, buf, 10) == 10);
    buf[10] = '\0';
    tprintf("changed memfd: %s\n", buf);

    sdl_frame(); /* State loaded here */

    sdl_quit();
    close(fd);
    return 0;
}
