#!/bin/bash
set -e
echo "=== Smart Hospital OS – rebuild all artefacts ==="
echo "gcc: $(gcc --version | head -1)"
echo

build_and_run() {
  local dir=$1
  local src=$2
  local bin=$3
  local extra=$4
  echo "[$dir] compiling $src ..."
  gcc -o /tmp/$bin $dir/src/$src $extra
  /tmp/$bin > $dir/output.txt 2>&1 || true
  echo "  output captured"
}

build_and_run task05-system-calls sysdemo.c sysdemo
strace -e openat,read,write,close /tmp/sysdemo > task05-system-calls/strace.txt 2>&1 || true

build_and_run task06-buffers copybuf.c copybuf
strace -c -e read /tmp/copybuf > task06-buffers/strace.txt 2>&1 || true

build_and_run task07-processes minishell.c minishell
gcc -o /tmp/minishell_double task07-processes/src/minishell_double.c
/tmp/minishell_double > task07-processes/double_print.txt 2>&1 || true

build_and_run task08-modes cli_test.c cli_test

build_and_run task10-measurements measure.c measure "-lpthread"
/usr/bin/time -p /tmp/measure > task10-measurements/time.txt 2>&1 || true

echo
echo "All rebuilds finished."
echo "See each task folder for output.txt, strace.txt, screenshot.txt, etc."
