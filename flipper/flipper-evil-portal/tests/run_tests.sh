#!/bin/bash
set -e

# Extract function from C file
sed -n '/void evil_portal_read_index_html(void \*context) {/,/^}/p' ../helpers/evil_portal_storage.c > extracted_function.c

# Compile test
gcc test_evil_portal_storage.c -o test_runner
./test_runner
