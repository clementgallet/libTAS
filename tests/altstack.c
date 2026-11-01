// Check that game-installed SIGSYS handler+altstack survive savestate restore.
#include <assert.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "testlib.h"

static stack_t g_altstack;
static volatile sig_atomic_t g_hits;

static void on_signal(int sig) {
    (void)sig;
    g_hits++;
}

static void print_state(const char *tag) {
    struct sigaction cur;
    memset(&cur, 0, sizeof(cur));
    assert(sigaction(SIGSYS, NULL, &cur) == 0);

    stack_t cur_ss;
    memset(&cur_ss, 0, sizeof(cur_ss));
    assert(sigaltstack(NULL, &cur_ss) == 0);

    int handler_ok = (cur.sa_handler == on_signal) ? 1 : 0;
    int onstack_flag = (cur.sa_flags & SA_ONSTACK) ? 1 : 0;
    int altstack_enabled = (cur_ss.ss_flags & SS_DISABLE) ? 0 : 1;
    int altstack_ptr_ok = (cur_ss.ss_sp == g_altstack.ss_sp) ? 1 : 0;
    int altstack_size_ok = (cur_ss.ss_size == g_altstack.ss_size) ? 1 : 0;

    tprintf("altstack %s: handler=%d flag=%d enabled=%d ptr=%d size=%d hits=%d\n",
            tag,
            handler_ok,
            onstack_flag,
            altstack_enabled,
            altstack_ptr_ok,
            altstack_size_ok,
            (int)g_hits);
}

int main() {
    memset(&g_altstack, 0, sizeof(g_altstack));
    g_altstack.ss_sp = malloc(SIGSTKSZ);
    assert(g_altstack.ss_sp != NULL);
    g_altstack.ss_size = SIGSTKSZ;
    g_altstack.ss_flags = 0;
    assert(sigaltstack(&g_altstack, NULL) == 0);

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_signal;
    sa.sa_flags = SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    assert(sigaction(SIGSYS, &sa, NULL) == 0);

    sdl_init();

    sdl_frame();

    print_state("before save");

    sdl_frame(); /* State saved here */

    print_state("after save");

    sdl_frame();
    sdl_frame(); /* State loaded here */

    sdl_quit();
    free(g_altstack.ss_sp);
    return 0;
}
