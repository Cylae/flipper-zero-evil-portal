#!/bin/bash

# Extract functions for testing
sed -n '/static Storage \*evil_portal_open_storage/,/^}/p' ../helpers/evil_portal_storage.c > extracted_functions.c
sed -n '/static void evil_portal_close_storage/,/^}/p' ../helpers/evil_portal_storage.c >> extracted_functions.c
# We were extracting evil_portal_read_index_html twice. The first sed statement was implicitly matching something?
# No, `sed -n '/static void evil_portal_close_storage/,/^}/p'` actually captured until the FIRST closing brace, which was right.
# Wait, let's just copy the file and mock the includes.

cp ../helpers/evil_portal_storage.c extracted_functions.c
# We'll just define the mocks in test_storage.c and include the whole file, but first strip out #include "evil_portal_storage.h"
sed -i 's/#include "evil_portal_storage.h"//' extracted_functions.c

# Compile test
if gcc -g -O0 -fsanitize=address test_storage.c -o test_storage; then
    ./test_storage
else
    echo "Compilation failed!"
fi
