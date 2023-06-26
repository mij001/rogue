#!/bin/sh
# compile a snippet, run it, check the exit code or the output
cd "$(dirname "$0")/.."
pass=0
fail=0

check()
{
    printf '%s\n' "$2" > /tmp/rogue_case.rg
    if ! ./bin/rogue /tmp/rogue_case.rg >/dev/null 2>&1; then
        fail=$((fail + 1))
        printf 'FAIL %s (did not compile)\n' "$1"
        return
    fi
    out=$(/tmp/rogue_case)
    got=$?
    want=$3
    if [ -n "$4" ]; then
        got=$out
        want=$4
    fi
    if [ "$got" = "$want" ]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        printf 'FAIL %s: want %s got %s\n' "$1" "$want" "$got"
    fi
}

# a program that must not compile
refuse()
{
    printf '%s\n' "$2" > /tmp/rogue_bad.rg
    if ./bin/rogue /tmp/rogue_bad.rg >/dev/null 2>&1; then
        fail=$((fail + 1))
        printf 'FAIL %s (compiled but should not)\n' "$1"
    else
        pass=$((pass + 1))
    fi
}

. ./test/cases.sh

printf '%d passed, %d failed\n' "$pass" "$fail"
[ "$fail" -eq 0 ]
