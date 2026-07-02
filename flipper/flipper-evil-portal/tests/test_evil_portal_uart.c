#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <setjmp.h>
#include <string.h>

jmp_buf assert_jmp_buf;
bool assert_failed = false;

// Mock furi_assert
#define furi_assert(condition) \
    do { \
        if (!(condition)) { \
            assert_failed = true; \
            longjmp(assert_jmp_buf, 1); \
        } \
    } while(0)
#define furi_check(condition) furi_assert(condition)

// Mock Furi types
typedef void FuriThread;
typedef void FuriStreamBuffer;
typedef void FuriString;
#define RX_BUF_SIZE 1024
#define FuriHalUartIdUSART1 1
#define UART_CH FuriHalUartIdUSART1
typedef int UartIrqEvent;
#define UartIrqEventRXNE 1
#define SET_AP_CMD "setap"

#define FuriFlagWaitAny 0
#define FuriWaitForever 0
#define FuriFlagError 0

// Structs required by the source file
typedef struct {
    int BAUDRATE;
    bool has_command_queue;
    int command_index;
    const char *command_queue[1];
    void *ap_name;
    bool sent_ap;
    bool sent_reset;
    void *portal_logs;
} Evil_PortalApp;

// VERY IMPORTANT: evil_portal_uart.c expects Evil_PortalUart to be a typedef!
typedef struct Evil_PortalUart Evil_PortalUart;

// Pre-declare functions to fix warnings
void evil_portal_uart_tx(uint8_t *data, size_t len);

// Mock functions
void furi_stream_buffer_send(void* stream, void* data, size_t len, int timeout) {}
void furi_thread_flags_set(void* thread_id, uint32_t flags) {}
void* furi_thread_get_id(void* thread) { return NULL; }
uint32_t furi_thread_flags_wait(uint32_t flags, int options, int timeout) { return 1; }
size_t furi_stream_buffer_receive(void* stream, void* data, size_t len, int timeout) { return 0; }
void furi_stream_buffer_free(void* stream) {}
void* furi_stream_buffer_alloc(size_t size, size_t trigger_level) { return NULL; }
void* furi_thread_alloc() { return NULL; }
void furi_thread_set_name(void* thread, const char* name) {}
void furi_thread_set_stack_size(void* thread, size_t size) {}
void furi_thread_set_context(void* thread, void* context) {}
void furi_thread_set_callback(void* thread, void* cb) {}
void furi_thread_start(void* thread) {}
void furi_thread_join(void* thread) {}
void furi_thread_free(void* thread) {}
void* furi_string_alloc() { return NULL; }
void furi_string_cat(void* str, const char* data) {}
const char* furi_string_get_cstr(void* str) { return ""; }
size_t furi_string_size(void* str) { return 0; }
void furi_string_free(void* str) {}
size_t furi_string_utf8_length(void* str) { return 0; }
void furi_string_reset(void* str) {}
void furi_hal_uart_tx(int ch, uint8_t *data, size_t len) {}
void furi_hal_console_disable() {}
void furi_hal_console_enable() {}
void furi_hal_uart_set_br(int ch, int br) {}
void furi_hal_uart_set_irq_cb(int ch, void* cb, void* ctx) {}
void write_logs(void* str) {}

// Include the source file directly.
#include "temp_evil_portal_uart.c"

// Dummy callback
void dummy_cb(uint8_t *buf, size_t len, void *context) {}

void test_set_handle_rx_data_cb_valid() {
    assert_failed = false;
    Evil_PortalUart uart = {0};

    if (setjmp(assert_jmp_buf) == 0) {
        evil_portal_uart_set_handle_rx_data_cb(&uart, dummy_cb);
    }

    if (assert_failed) {
        printf("FAIL: Valid test failed assert\n");
        exit(1);
    }
    if (uart.handle_rx_data_cb != dummy_cb) {
        printf("FAIL: Callback not set\n");
        exit(1);
    }
    printf("PASS: test_set_handle_rx_data_cb_valid\n");
}

void test_set_handle_rx_data_cb_null_uart() {
    assert_failed = false;

    if (setjmp(assert_jmp_buf) == 0) {
        evil_portal_uart_set_handle_rx_data_cb(NULL, dummy_cb);
        printf("FAIL: Null UART didn't fail assert\n");
        exit(1);
    }

    if (!assert_failed) {
        printf("FAIL: Null UART didn't set assert_failed\n");
        exit(1);
    }
    printf("PASS: test_set_handle_rx_data_cb_null_uart\n");
}

int main() {
    test_set_handle_rx_data_cb_valid();
    test_set_handle_rx_data_cb_null_uart();
    printf("All tests passed.\n");
    return 0;
}
