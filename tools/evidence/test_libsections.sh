#!/bin/sh
# Build libsections and check it against a library, an image and maps this script makes itself.
# No game or SDK data is involved.
#
#   sh tools/evidence/test_libsections.sh          (uses cc)
#   CC=gcc sh tools/evidence/test_libsections.sh

set -u

here=$(cd "$(dirname "$0")" && pwd)
work=${TMPDIR:-/tmp}/libsections-test.$$
mkdir "$work" || exit 1
trap 'rm -rf "$work"' EXIT
trap 'exit 1' HUP INT TERM

${CC:-cc} -std=c99 -O2 -Wall -Wextra -o "$work/libsections" "$here/libsections.c" || exit 1

# An object with one 12-byte code section, a relocation at its byte 1 and the symbol "f":
# header 20, section 40, code 12, relocation 10, symbol 18, string table 4 bytes.
{
    printf '\114\001\001\000\000\000\000\000\122\000\000\000\001\000\000\000\000\000\000\000'
    printf '.text\000\000\000\000\000\000\000\000\000\000\000\014\000\000\000\074\000\000\000'
    printf '\110\000\000\000\000\000\000\000\001\000\000\000\040\000\020\140'
    printf '\350\000\000\000\000\213\304\203\300\004\303\220'
    printf '\001\000\000\000\000\000\000\000\024\000'
    printf 'f\000\000\000\000\000\000\000\000\000\000\000\001\000\040\000\002\000'
    printf '\004\000\000\000'
} > "$work/object"
size=$(wc -c < "$work/object" | tr -d ' ')
{
    printf '!<arch>\n'
    printf '%-16s%-12s%-6s%-6s%-8s%-10s`\n' 'a.obj/' 0 0 0 0 "$size"
    cat "$work/object"
} > "$work/test.lib"

# The image holds the code at 0x10 with its call filled in.
{
    printf '0123456789abcdef'
    printf '\350\021\042\063\104\213\304\203\300\004\303\220'
    printf 'tail'
} > "$work/image"

failures=0

# check NAME STATUS MAP-LINE [OTHERS]: run the tool on a one-line map.
check() {
    printf '# Image\n%b\n' "$3" > "$work/map"
    "$work/libsections" "$work/test.lib" "$work/image" "$work/map" ${4:-} > "$work/out" 2>&1
    status=$?
    if [ "$status" -ne "$2" ]; then
        echo "FAIL: $1: exit $status, expected $2"
        cat "$work/out"
        failures=$((failures + 1))
    fi
}

check 'an identical function' 0 '10-1c\tf\tidentical: a.obj; Intel C++'
check 'a part of the section' 0 '10-1b\tf\tidentical: a.obj'
check 'two intervals' 0 '10-12,14-1c\tf\tidentical: a.obj'
check 'another place' 1 '11-1c\tf\tidentical: a.obj'
check 'past the section' 1 '10-1d\tf\tidentical: a.obj'
check 'another member' 1 '10-1c\tf\tidentical: b.obj'
check 'another symbol' 1 '10-1c\tg\tidentical: a.obj'
check 'no evidence' 1 '10-1c\tf'
check 'an earlier interval past the section' 1 '10-2000,14-1c\tf\tidentical: a.obj'
check 'a later interval before the section' 1 '10-1c,0-8\tf\tidentical: a.obj'
check 'an interval without an end' 1 '10\tf\tidentical: a.obj'
check 'an empty interval' 1 '10-10\tf\tidentical: a.obj'
check 'other evidence without notice' 1 '10-1c\tf\ttrust me'
check 'other evidence with notice' 0 '10-1c\tf\tits address is in a table' 1
grep -q '1 with other evidence' "$work/out" || { echo 'FAIL: other evidence is not reported'; failures=$((failures + 1)); }

# Damaged objects: a section number, an optional header size and a symbol count that lead outside the file.
damage() {
    cp "$work/test.lib" "$work/good.lib"
    printf "$2" | dd of="$work/test.lib" bs=1 seek=$((68 + $3)) conv=notrunc 2>/dev/null
    check "$1" 1 '10-1c\tf\tidentical: a.obj'
    cp "$work/good.lib" "$work/test.lib"
}
damage 'an optional header past the end' '\377\377' 16
damage 'a symbol table past the end' '\377\377\377\177' 8
damage 'too many symbols' '\377\377\377\177' 12
damage 'a section past the end' '\377\377\377\177' 40

[ "$failures" -eq 0 ] && echo 'libsections: all checks passed'
exit "$((failures != 0))"
