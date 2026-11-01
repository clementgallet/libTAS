check_PROGRAMS = \
	basic \
	fd_content \
	mmap_types \
	memfd_state \
	pipes \
	altstack \
	tls_threads \
	thread_restore

AM_CFLAGS = $(SDL2_CFLAGS)
LDADD = $(SDL2_LIBS)

basic_SOURCES = basic.c
fd_content_SOURCES = fd_content.c
mmap_types_SOURCES = mmap_types.c
memfd_state_SOURCES = memfd_state.c
pipes_SOURCES = pipes.c
altstack_SOURCES = altstack.c
tls_threads_SOURCES = tls_threads.c
thread_restore_SOURCES = thread_restore.c

noinst_HEADERS = testlib.h

TESTS = $(check_PROGRAMS)
LOG_COMPILER = $(SHELL) $(srcdir)/run-tests.sh
AM_TESTS_ENVIRONMENT = \
	srcdir='$(srcdir)' \
	top_builddir='$(top_builddir)'

.NOTPARALLEL: check-TESTS

EXTRA_DIST = \
	run-tests.sh \
	testscript.lua \
	outputs/basic.txt \
	outputs/fd_content.txt \
	outputs/mmap_types.txt \
	outputs/memfd_state.txt \
	outputs/pipes.txt \
	outputs/altstack.txt \
	outputs/tls_threads.txt \
	outputs/thread_restore.txt

CLEANFILES = \
	basic.txt \
	fd_content.txt \
	mmap_types.txt \
	memfd_state.txt \
	pipes.txt \
	altstack.txt \
	tls_threads.txt \
	thread_restore.txt
