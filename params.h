#ifndef PARAMS_H
#define PARAMS_H

#define MARGIN 5

// Display dimensions and pagination constants
#define DISPLAY_WIDTH 264
#define DISPLAY_HEIGHT 176

// Content area calculations (accounting for header, footer, margins)
#define CONTENT_AREA_HEIGHT 120  // DISPLAY_HEIGHT - header(25px) - footer(20px) - margins(11px)
#define READING_FONT_LINE_HEIGHT 18  // Line height for Roboto 10pt font
#define MAX_LINES_PER_PAGE 7      // CONTENT_AREA_HEIGHT / READING_FONT_LINE_HEIGHT

#define CONTENT_AREA_WIDTH (DISPLAY_WIDTH - 2 * MARGIN)  // 264 - 10 = 254px

// Pagination constants
#define CHARACTERS_PER_LINE 34    // Average characters that fit per line
#define VISUAL_PAGE_CHARACTER_LIMIT (MAX_LINES_PER_PAGE * CHARACTERS_PER_LINE)  // ~245 chars

// Display refresh optimization - full refresh only
#define REFRESH_FULL_WINDOW    0   // Full page refresh only (3-5s)

// Header height - includes title, separator, and gap (y=15 title + 5px gap + separator at y=20)
#define HEADER_HEIGHT 30

// Button configuration
# 
#define BUTTON_NEXT_PIN    GPIO_NUM_25
#define BUTTON_PREV_PIN    GPIO_NUM_26
#define BUTTON_MENU_PIN    GPIO_NUM_27

#define BUTTON_DEBOUNCE_DELAY_MS  100

#endif // PARAMS_H
