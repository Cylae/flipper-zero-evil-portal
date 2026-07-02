#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

// Mock types
typedef void Storage;
typedef void File;
#define FSE_OK 0
#define FSAM_READ 1
#define FSOM_OPEN_EXISTING 1
#define EVIL_PORTAL_INDEX_SAVE_PATH "test/path"

typedef struct {
    uint16_t size;
} FileInfo;

typedef struct {
    uint8_t *index_html;
} Evil_PortalApp;

// Mocks state
static bool storage_stat_success = true;
static bool file_open_success = true;
static const char* mock_file_content = "<html>Test file content!</html>";
static size_t mock_file_read_offset = 0;

// Mock functions
Storage* evil_portal_open_storage() {
    return (Storage*)0x1234;
}

void evil_portal_close_storage() {
}

int storage_common_stat(Storage *storage, const char* path, FileInfo *fi) {
    if (storage_stat_success) {
        fi->size = strlen(mock_file_content);
        return FSE_OK;
    }
    return -1; // FSE_NOT_EXIST
}

File* storage_file_alloc(Storage *storage) {
    return (File*)0x5678;
}

bool storage_file_open(File *file, const char* path, int mode, int options) {
    mock_file_read_offset = 0;
    return file_open_success;
}

uint16_t storage_file_read(File *file, void *buff, uint16_t bytes_to_read) {
    size_t remaining = strlen(mock_file_content) - mock_file_read_offset;
    uint16_t to_read = bytes_to_read < remaining ? bytes_to_read : remaining;
    memcpy(buff, mock_file_content + mock_file_read_offset, to_read);
    mock_file_read_offset += to_read;
    return to_read;
}

void storage_file_close(File *file) {
}

void storage_file_free(File *file) {
}

// Extract function
#include "extracted_function.c"

// Tests
void test_successful_read() {
    Evil_PortalApp app = {0};
    storage_stat_success = true;
    file_open_success = true;

    evil_portal_read_index_html(&app);

    if (app.index_html == NULL) {
        printf("FAIL: test_successful_read - app.index_html is NULL\n");
        exit(1);
    }

    if (memcmp(app.index_html, mock_file_content, strlen(mock_file_content)) != 0) {
        printf("FAIL: test_successful_read - content mismatch\n");
        exit(1);
    }

    // Check for null terminator
    if (app.index_html[strlen(mock_file_content)] != '\0') {
        printf("FAIL: test_successful_read - missing null terminator\n");
        exit(1);
    }

    free(app.index_html);
    printf("PASS: test_successful_read\n");
}

void test_stat_fails() {
    Evil_PortalApp app = {0};
    storage_stat_success = false;

    evil_portal_read_index_html(&app);

    if (app.index_html == NULL) {
        printf("FAIL: test_stat_fails - app.index_html is NULL\n");
        exit(1);
    }

    // Check if error message is assigned
    if (strstr((char*)app.index_html, "Unable to read the html file") == NULL) {
        printf("FAIL: test_stat_fails - error message mismatch\n");
        exit(1);
    }
    free(app.index_html);
    printf("PASS: test_stat_fails\n");
}

int main() {
    printf("Running tests...\n");
    test_stat_fails(); // Run stat fails first to avoid crashing if successful read crashes
    test_successful_read();
    printf("All tests finished.\n");
    return 0;
}
