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

// Display refresh optimization
#define REFRESH_PARTIAL_WINDOW 0   // Main text + footer only - fast (~200ms)
#define REFRESH_FULL_WINDOW    1   // Full page - slow (3-5s)
#define REFRESH_BULK_MODE      2   // N pages at once

// Default refresh mode - start with partial for faster navigation
#define DEFAULT_REFRESH_MODE REFRESH_PARTIAL_WINDOW

// Bulk refresh threshold - force full refresh every N pages
#define BULK_REFRESH_THRESHOLD 5

// Header height - includes title, separator, and gap (y=15 title + 5px gap + separator at y=20)
#define HEADER_HEIGHT 30

// Partial refresh area (main text + footer, excluding header)
// Starts at y=HEADER_HEIGHT and goes to bottom (176)
#define PARTIAL_REFRESH_HEIGHT (DISPLAY_HEIGHT - HEADER_HEIGHT)

#endif // PARAMS_H
