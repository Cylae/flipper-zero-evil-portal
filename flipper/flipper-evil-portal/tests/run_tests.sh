#!/bin/bash
set -e
cd "$(dirname "$0")"

# We copy the source file to a temp file in this directory to allow resolving the empty mock headers.
cp ../evil_portal_uart.c ./temp_evil_portal_uart.c

# Provide mock empty headers for local includes in evil_portal_uart.c
touch evil_portal_app_i.h
touch evil_portal_uart.h
mkdir -p helpers
touch helpers/evil_portal_storage.h

# Ensure cleanup on exit, even if tests fail
cleanup() {
    rm -f test_uart temp_evil_portal_uart.c evil_portal_app_i.h evil_portal_uart.h
    rm -rf helpers
}
trap cleanup EXIT

# Compile
gcc -I. -o test_uart test_evil_portal_uart.c
./test_uart
