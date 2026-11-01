// Check restoration of multiple mmap-backed memory types.
#define _GNU_SOURCE
#include <assert.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "testlib.h"

int main() {
    const char *path = "/tmp/libtas-mmap-types";
    int fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0644);
    assert(fd >= 0);
    assert(ftruncate(fd, 4096) == 0);

    int *anon_priv = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    int *anon_shared = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    int *file_priv = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    int *file_shared = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    assert(anon_priv != MAP_FAILED);
    assert(anon_shared != MAP_FAILED);
    assert(file_priv != MAP_FAILED);
    assert(file_shared != MAP_FAILED);

    anon_priv[0] = 10;
    anon_shared[0] = 20;
    file_priv[0] = 30;
    file_shared[0] = 40;
    assert(msync(file_shared, 4096, MS_SYNC) == 0);

    sdl_init();

    sdl_frame();

    tprintf("saved mmap: %d %d %d %d\n", anon_priv[0], anon_shared[0], file_priv[0], file_shared[0]);

    sdl_frame(); /* State saved here */

    tprintf("after save mmap: %d %d %d %d\n", anon_priv[0], anon_shared[0], file_priv[0], file_shared[0]);

    sdl_frame();

    anon_priv[0] += 1;
    anon_shared[0] += 1;
    file_priv[0] += 1;
    file_shared[0] += 1;
    assert(msync(file_shared, 4096, MS_SYNC) == 0);
    tprintf("changed mmap: %d %d %d %d\n", anon_priv[0], anon_shared[0], file_priv[0], file_shared[0]);

    sdl_frame(); /* State loaded here */
    sdl_quit();

    munmap(anon_priv, 4096);
    munmap(anon_shared, 4096);
    munmap(file_priv, 4096);
    munmap(file_shared, 4096);
    close(fd);
    unlink(path);
    return 0;
}
