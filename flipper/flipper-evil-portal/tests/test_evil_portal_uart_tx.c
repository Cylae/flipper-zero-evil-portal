#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

#define UART_CH 1 // mock FuriHalUartIdUSART1

// Mock variables to capture hal api call
int mock_uart_ch = -1;
uint8_t *mock_data = NULL;
size_t mock_len = 0;

void furi_hal_uart_tx(int ch, uint8_t *data, size_t len) {
    mock_uart_ch = ch;
    mock_data = data;
    mock_len = len;
}

// Include the extracted function under test so it gets the mock and defines
#include "extracted_evil_portal_uart_tx.c"

void test_evil_portal_uart_tx_normal() {
    uint8_t test_data[] = "hello";
    size_t test_len = 5;

    // Reset mock
    mock_uart_ch = -1;
    mock_data = NULL;
    mock_len = 0;

    evil_portal_uart_tx(test_data, test_len);

    assert(mock_uart_ch == UART_CH);
    assert(mock_data == test_data);
    assert(mock_len == test_len);
    printf("test_evil_portal_uart_tx_normal passed!\n");
}

void test_evil_portal_uart_tx_empty() {
    uint8_t test_data[] = "";
    size_t test_len = 0;

    // Reset mock
    mock_uart_ch = -1;
    mock_data = NULL;
    mock_len = 0;

    evil_portal_uart_tx(test_data, test_len);

    assert(mock_uart_ch == UART_CH);
    assert(mock_data == test_data);
    assert(mock_len == test_len);
    printf("test_evil_portal_uart_tx_empty passed!\n");
}

int main() {
    test_evil_portal_uart_tx_normal();
    test_evil_portal_uart_tx_empty();
    printf("All evil_portal_uart_tx tests passed!\n");
    return 0;
}
