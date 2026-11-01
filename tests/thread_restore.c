// Check that thread termination/recreation state is recovered by savestate.
#include <assert.h>
#include <pthread.h>

#include "testlib.h"

static pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_cv = PTHREAD_COND_INITIALIZER;

static int g_stop = 0;
static int g_alive = 0;
static int g_started = 0;
static int g_exited = 0;
static int g_next_id = 1;
static int g_last_started_id = 0;
static int g_last_exited_id = 0;

static void* worker(void *arg) {
    int id = (int)(intptr_t)arg;

    pthread_mutex_lock(&g_mutex);
    g_alive = 1;
    g_started++;
    g_last_started_id = id;
    pthread_cond_broadcast(&g_cv);

    while (!g_stop) {
        pthread_cond_wait(&g_cv, &g_mutex);
    }

    g_alive = 0;
    g_exited++;
    g_last_exited_id = id;
    pthread_cond_broadcast(&g_cv);
    pthread_mutex_unlock(&g_mutex);
    return NULL;
}

static pthread_t g_thread;
static int g_thread_valid = 0;

static void wait_until_alive(int value) {
    pthread_mutex_lock(&g_mutex);
    while (g_alive != value) {
        pthread_cond_wait(&g_cv, &g_mutex);
    }
    pthread_mutex_unlock(&g_mutex);
}

static void start_worker(void) {
    int id = g_next_id++;
    assert(pthread_create(&g_thread, NULL, worker, (void*)(intptr_t)id) == 0);
    g_thread_valid = 1;
    wait_until_alive(1);
}

static void stop_worker(void) {
    pthread_mutex_lock(&g_mutex);
    g_stop = 1;
    pthread_cond_broadcast(&g_cv);
    pthread_mutex_unlock(&g_mutex);

    wait_until_alive(0);
    assert(g_thread_valid);
    assert(pthread_join(g_thread, NULL) == 0);
    g_thread_valid = 0;
    g_stop = 0;
}

int main() {
    start_worker();

    sdl_init();

    sdl_frame();
    sdl_frame(); /* State saved here */

    pthread_mutex_lock(&g_mutex);
    tprintf("threads after save: alive=%d started=%d exited=%d sid=%d eid=%d\n",
            g_alive, g_started, g_exited, g_last_started_id, g_last_exited_id);
    pthread_mutex_unlock(&g_mutex);

    sdl_frame();

    stop_worker();
    start_worker();

    pthread_mutex_lock(&g_mutex);
    tprintf("threads before load: alive=%d started=%d exited=%d sid=%d eid=%d\n",
            g_alive, g_started, g_exited, g_last_started_id, g_last_exited_id);
    pthread_mutex_unlock(&g_mutex);

    sdl_frame(); /* State loaded here */

    if (g_thread_valid) {
        stop_worker();
    }

    sdl_quit();
    return 0;
}
