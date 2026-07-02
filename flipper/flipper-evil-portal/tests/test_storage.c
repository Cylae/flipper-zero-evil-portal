#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define FSAM_READ 1
#define FSAM_WRITE 2
#define FSOM_OPEN_EXISTING 1
#define FSOM_CREATE_ALWAYS 2
#define FSE_OK 0
#define EVIL_PORTAL_INDEX_SAVE_PATH "/ext/evil_portal/index.html"
#define EVIL_PORTAL_AP_SAVE_PATH "/ext/evil_portal/ap.txt"
#define EVIL_PORTAL_LOG_SAVE_PATH "/ext/evil_portal/logs"

typedef struct Storage Storage;
typedef struct File File;
typedef struct FuriString FuriString;

typedef struct {
    uint8_t* index_html;
    uint8_t* ap_name;
} Evil_PortalApp;

typedef struct {
    size_t size;
} FileInfo;

void furi_record_close(const char* name) {}
Storage* furi_record_open(const char* name) { return (Storage*)1; }

int storage_common_stat(Storage* storage, const char* path, FileInfo* fi) {
    if (strcmp(path, EVIL_PORTAL_INDEX_SAVE_PATH) == 0) {
        fi->size = 11;
        return FSE_OK;
    }
    if (strcmp(path, EVIL_PORTAL_AP_SAVE_PATH) == 0) {
        fi->size = 10;
        return FSE_OK;
    }
    return -1;
}

File* storage_file_alloc(Storage* storage) {
    return (File*)1;
}

bool storage_file_open(File* file, const char* path, int access_mode, int open_mode) {
    return true;
}

uint16_t storage_file_read(File* file, void* buff, uint16_t bytes_to_read) {
    memset(buff, 'A', bytes_to_read);
    return bytes_to_read;
}

void storage_file_close(File* file) {}
void storage_file_free(File* file) {}
bool storage_file_exists(Storage* storage, const char* path) { return false; }
void storage_simply_mkdir(Storage* storage, const char* path) {}
void storage_file_write(File* file, const void* buff, uint16_t bytes_to_write) {}
const char* furi_string_get_cstr(FuriString* string) { return ""; }
size_t furi_string_utf8_length(FuriString* string) { return 0; }

#define RECORD_STORAGE "storage"

#include "extracted_functions.c"

int main() {
    Evil_PortalApp app = {0};

    printf("Testing evil_portal_read_index_html...\n");
    evil_portal_read_index_html(&app);
    if (app.index_html != NULL) {
        printf("Index HTML read, size check (should be null-terminated)...\n");
        // Verify null termination and size
        if (app.index_html[11] == '\0') {
            printf("Index HTML null terminated successfully.\n");
        } else {
            printf("FAIL: Index HTML not null terminated!\n");
            return 1;
        }
        free(app.index_html);
    } else {
        printf("FAIL: Index HTML allocation failed!\n");
        return 1;
    }

    printf("Testing evil_portal_read_ap_name...\n");
    evil_portal_read_ap_name(&app);
    if (app.ap_name != NULL) {
        printf("AP Name read, size check (should be null-terminated)...\n");
        // Verify null termination and size
        if (app.ap_name[10] == '\0') {
            printf("AP Name null terminated successfully.\n");
        } else {
            printf("FAIL: AP Name not null terminated!\n");
            return 1;
        }
        free(app.ap_name);
    } else {
        printf("FAIL: AP Name allocation failed!\n");
        return 1;
    }

    printf("All tests finished and passed!\n");
    return 0;
}
