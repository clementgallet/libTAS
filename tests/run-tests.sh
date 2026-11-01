#!/bin/sh
set -eu

LIBTAS="${top_builddir}/src/program/libTAS"
LIBTAS_SO="${top_builddir}/src/library/libtas.so"
DEFAULT_LUA_SCRIPT="${srcdir}/testscript.lua"
LOCKDIR="${top_builddir}/tests/.libtas-tests.lockdir"

if [ "$#" -ne 1 ]; then
    echo "Usage: $0 <test-binary-path>" >&2
    exit 2
fi

test_path="$1"
test_name="$(basename "$test_path")"
expected="${srcdir}/outputs/${test_name}.txt"
output="${test_name}.txt"
lua_script="${srcdir}/${test_name}.lua"

if [ ! -f "$lua_script" ]; then
    lua_script="$DEFAULT_LUA_SCRIPT"
fi

acquired_lock=0
cleanup() {
    rm -f /tmp/libtas-fd-content
    rm -f "$test_path"
    if [ "$acquired_lock" -eq 1 ]; then
        rmdir "$LOCKDIR" 2>/dev/null || true
    fi
}
trap cleanup EXIT INT TERM HUP

while ! mkdir "$LOCKDIR" 2>/dev/null; do
    :
done
acquired_lock=1

rm -f /tmp/libtas-fd-content "$output"

attempt=1
max_attempts=3
while [ "$attempt" -le "$max_attempts" ]; do
    if "$LIBTAS" --libtas-so-path "$LIBTAS_SO" -l "$lua_script" -n -q "$test_path" < /dev/null > "$output"; then
        break
    fi

    if [ "$attempt" -eq "$max_attempts" ]; then
        echo "libTAS failed while running $test_name" >&2
        exit 1
    fi

    attempt=$((attempt + 1))
done

if ! diff -u "$expected" "$output"; then
    exit 1
fi

exit 0
