// Font includes - using Roboto fonts for better readability
#ifndef DISPLAY_H
#define DISPLAY_H

#include "Fonts/RobotoRegular_euro9pt8b.h"  // Main reading font - 9pt
#include "Fonts/RobotoRegular_euro10pt8b.h" // Main reading font - 10pt
#include "Fonts/RobotoBold_euro10pt8b.h"    // UI/Title font - 10pt bold
#include <algorithm> // For min function
#include <cstring>   // For strncpy, strlen, strchr
#include <cstdint>   // For uint8_t
#include <GxEPD2_BW.h>
#include <GxEPD2_3C.h>

// Forward declaration of display object
extern GxEPD2_3C<GxEPD2_270c, GxEPD2_270c::HEIGHT> display;

// Include params for MARGIN constant
#include "params.h"

// Font definitions - note: font names use underscores
#define FONT_READING_9PT Roboto_Regular9pt8b   // Primary reading font (smaller)
#define FONT_READING_10PT Roboto_Regular10pt8b // Primary reading font (larger) 
#define FONT_UI Roboto_Bold10pt8b             // UI elements and headers

// Global refresh mode variables
extern int g_refreshMode;
extern int g_pageCounter;
extern int g_bulkRefreshThreshold;
extern bool g_firstDisplay;

// Function declarations (implementation in display.cpp)
void drawUITextRightAlign(int x, int y, const char* text, int color);
void drawUITextCenterAlign(int x, int y, const char* text, int color);
void drawReadingTextCenterAlign(int x, int y, const char* text, int color);
void displayError(const char* text);
void drawPageHeader(const char* title);
void drawPageFooter(const char* text);
int getLineHeightForFont(const GFXfont* font);
void displayReadingText(const char* text, int x, int y, int maxWidth);
void displayTestPage();
void clearDisplay();

// Refresh control functions
void setRefreshMode(int mode);  // 0=partial, 1=full
void forceFullRefresh();        // Force immediate full refresh
void initDisplayForBoot();      // Initialize for boot with full refresh
int getPageCounter();           // Debug: current page in cycle

#endif // DISPLAY_H

