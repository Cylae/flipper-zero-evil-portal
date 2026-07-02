#!/bin/bash
set -e
cd "$(dirname "$0")"

echo "Extracting evil_portal_uart_tx..."
sed -n '/void evil_portal_uart_tx/,/^}/p' ../evil_portal_uart.c > extracted_evil_portal_uart_tx.c

echo "Compiling tests..."
gcc test_evil_portal_uart_tx.c -o test_evil_portal_uart_tx

echo "Running tests..."
./test_evil_portal_uart_tx

echo "Cleaning up..."
rm extracted_evil_portal_uart_tx.c test_evil_portal_uart_tx
