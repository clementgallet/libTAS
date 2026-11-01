check_PROGRAMS = \
	basic \
	fd_content

AM_CFLAGS = $(SDL2_CFLAGS)
LDADD = $(SDL2_LIBS)

basic_SOURCES = basic.c
fd_content_SOURCES = fd_content.c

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
	outputs/fd_content.txt

CLEANFILES = \
	basic.txt \
	fd_content.txt
