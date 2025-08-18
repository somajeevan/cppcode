#ifndef COLOR_UTILITIES_H
#define COLOR_UTILITIES_H

#include <string>
#include <iostream>

/**
 * @file ColorUtilities.h
 * @brief Cross-platform console color support utilities for enhanced user interface
 * @author Rain-Sensing Wiper System Team
 * @date 2024
 */

/**
 * @brief ANSI color codes for cross-platform terminal color support
 * 
 * These color codes provide consistent color output across different terminal
 * environments. They use standard ANSI escape sequences that are widely
 * supported by modern terminals and console applications.
 */
#define COLOR_RESET   "\033[0m"     ///< Reset to default terminal color
#define COLOR_RED     "\033[31m"    ///< Red text color for errors and alerts
#define COLOR_GREEN   "\033[32m"    ///< Green text color for success and normal operation
#define COLOR_YELLOW  "\033[33m"    ///< Yellow text color for warnings and medium priority
#define COLOR_BLUE    "\033[34m"    ///< Blue text color for information and manual mode
#define COLOR_MAGENTA "\033[35m"    ///< Magenta text color for special states
#define COLOR_CYAN    "\033[36m"    ///< Cyan text color for timestamps and light spray
#define COLOR_WHITE   "\033[37m"    ///< White text color for standard text
#define COLOR_GRAY    "\033[90m"    ///< Gray text color for disabled states (OFF)
#define COLOR_DEFAULT "\033[0m"     ///< Default terminal color (same as RESET)

/**
 * @brief Windows-specific constant for enabling ANSI color processing
 * 
 * This constant is used with Windows Console API to enable ANSI escape
 * sequence processing in Windows terminals that don't support it by default.
 */
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

/**
 * @brief Enables ANSI color support in Windows terminal environments
 * 
 * Configures Windows console to properly interpret ANSI escape sequences
 * for color output. This function is essential for color support on Windows
 * platforms where ANSI processing is not enabled by default.
 * 
 * The function:
 * - Gets the current console output handle
 * - Retrieves current console mode settings
 * - Adds ENABLE_VIRTUAL_TERMINAL_PROCESSING flag
 * - Updates console mode to support ANSI sequences
 * 
 * @post Windows console is configured to support ANSI color codes
 * @note This function is Windows-specific and has no effect on other platforms
 * @note Should be called once during application initialization
 */
void enableAnsiColorSupport();

/**
 * @brief Prints text to console with specified color formatting
 * 
 * Outputs text with the specified ANSI color code, providing enhanced
 * visual feedback in the user interface. The function automatically
 * handles color code application and reset to prevent color bleeding
 * to subsequent output.
 * 
 * Usage example:
 * @code
 * printColoredText("Error: Sensor failure", COLOR_RED);
 * printColoredText("System ready", COLOR_GREEN);
 * @endcode
 * 
 * @param textMessage The text content to display
 * @param colorCode ANSI color code to apply (use COLOR_* constants)
 * @pre textMessage should be a valid string
 * @pre colorCode should be a valid ANSI color escape sequence
 * @post Text is printed to console with specified color
 * @post Console color is reset to default after printing
 * @note Color output depends on terminal support for ANSI sequences
 */
void printColoredText(const std::string& textMessage, const std::string& colorCode);

#endif // COLOR_UTILITIES_H