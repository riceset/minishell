#!/bin/sh
set -eu
# Controlled environment: do not print or inherit private variables.
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
printf 'echo "hello world"\ncd /\n/bin/pwd\nenv\nexit 7\n' |
    env -i PATH=/usr/bin:/bin HOME=/tmp DEMO=a=b EMPTY= ./minishell > "$tmp/output" || status=$?
test "${status:-0}" -eq 7
grep -qx 'hello world' "$tmp/output"
grep -qx '/' "$tmp/output"
grep -qx 'DEMO=a=b' "$tmp/output"
grep -qx 'EMPTY=' "$tmp/output"
grep -qx 'PWD=/' "$tmp/output"
echo 'PASS: external command, cd, env, and exit status'
printf 'not_a_real_command_42\n' | env -i PATH=/usr/bin:/bin ./minishell > "$tmp/output" 2>&1 || missing=$?
test "${missing:-0}" -eq 127
grep -q 'command not found' "$tmp/output"
printf '/bin/echo absolute\n' | env -i ./minishell | grep -qx absolute
printf 'echo hi | cat\n' | env -i PATH=/usr/bin:/bin ./minishell > "$tmp/output" 2>&1 || invalid=$?
test "${invalid:-0}" -eq 2
grep -q 'unsupported operator' "$tmp/output"
echo 'PASS: missing command, no PATH, and unsupported syntax'
printf '' | env -i ./minishell
echo 'PASS: clean exit at EOF'
