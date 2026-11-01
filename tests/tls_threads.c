// Check that a worker thread recreated by savestate keeps a correct TLS segment.
#include <assert.h>
#include <pthread.h>
#include <stdint.h>

#include "testlib.h"

static __thread int tls_value;

enum {
    CMD_NONE = 0,
    CMD_GET = 1,
    CMD_SET = 2,
    CMD_STOP = 3,
};

static pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_req = PTHREAD_COND_INITIALIZER;
static pthread_cond_t g_ack = PTHREAD_COND_INITIALIZER;
static int g_cmd = CMD_NONE;
static int g_arg = 0;
static int g_result = 0;

static void* worker(void *arg) {
    (void)arg;

    /* Worker starts with a TLS value distinct from main thread. */
    tls_value = 111;

    pthread_mutex_lock(&g_mutex);
    while (1) {
        while (g_cmd == CMD_NONE) {
            pthread_cond_wait(&g_req, &g_mutex);
        }

        if (g_cmd == CMD_STOP) {
            break;
        }

        if (g_cmd == CMD_GET) {
            g_result = tls_value;
        } else if (g_cmd == CMD_SET) {
            tls_value = g_arg;
            g_result = tls_value;
        }

        g_cmd = CMD_NONE;
        pthread_cond_signal(&g_ack);
    }
    pthread_mutex_unlock(&g_mutex);

    return NULL;
}

static int worker_request(int cmd, int arg) {
    pthread_mutex_lock(&g_mutex);

    g_cmd = cmd;
    g_arg = arg;
    pthread_cond_signal(&g_req);

    while (g_cmd != CMD_NONE) {
        pthread_cond_wait(&g_ack, &g_mutex);
    }

    int ret = g_result;
    pthread_mutex_unlock(&g_mutex);
    return ret;
}

int main() {
    pthread_t th;
    assert(pthread_create(&th, NULL, worker, NULL) == 0);

    /* Main thread has its own TLS instance. */
    tls_value = 777;

    sdl_init();

    sdl_frame();
    sdl_frame(); /* State saved here */

    int worker_tls = worker_request(CMD_GET, 0);
    tprintf("tls saved: main=%d worker=%d\n", tls_value, worker_tls);

    sdl_frame();

    tls_value = 888;
    worker_tls = worker_request(CMD_SET, 222);
    tprintf("tls changed: main=%d worker=%d\n", tls_value, worker_tls);

    sdl_frame(); /* State loaded here */

    pthread_mutex_lock(&g_mutex);
    g_cmd = CMD_STOP;
    pthread_cond_signal(&g_req);
    pthread_mutex_unlock(&g_mutex);
    assert(pthread_join(th, NULL) == 0);

    sdl_quit();
    return 0;
}
