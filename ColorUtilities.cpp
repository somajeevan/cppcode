/**
 * @file ColorUtilities.cpp
 * @brief Implementation of cross-platform console color support utilities
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

#include "ColorUtilities.h"
#include <windows.h>

void enableAnsiColorSupport() {
    // Enable ANSI color processing on Windows platforms
    // Modern Windows terminals support ANSI escape sequences when properly configured
    #ifdef _WIN32
    HANDLE consoleOutputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    if (consoleOutputHandle != INVALID_HANDLE_VALUE) {
        DWORD consoleMode = 0;
        if (GetConsoleMode(consoleOutputHandle, &consoleMode)) {
            // Add virtual terminal processing flag to enable ANSI sequences
            consoleMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(consoleOutputHandle, consoleMode);
        }
    }
    #endif
    // On Unix-like systems (Linux, macOS), ANSI colors are typically supported by default
}

void printColoredText(const std::string& textMessage, const std::string& colorCode) {
    // Print text with specified color and automatically reset to default
    // This prevents color bleeding to subsequent console output
    std::cout << colorCode << textMessage << COLOR_RESET;
}