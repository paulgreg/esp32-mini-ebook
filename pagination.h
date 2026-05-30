// Pagination functions for ESP32 mini ebook reader
// Handles text breaking, line measurement, and visual pagination

#ifndef PAGINATION_H
#define PAGINATION_H

#include "params.h"
#include <cstring>
#include <GxEPD2_3C.h>

extern GxEPD2_3C<GxEPD2_270c, GxEPD2_270c::HEIGHT> display;

// Structure to represent a line of text with character positions
struct TextLine {
    uint32_t charStart;  // Starting character position in content
    uint32_t charEnd;    // Ending character position in content (exclusive)
    int width;           // Total width of the line in pixels
    bool isParagraphStart; // True if this line starts a new paragraph
};

// Structure to represent a complete page layout
struct PageLayout {
    TextLine lines[MAX_LINES_PER_PAGE];
    uint32_t lineCount;
    uint32_t contentStart;  // Starting character position
    uint32_t contentEnd;    // Ending character position (exclusive)
    bool complete;          // True if page is complete (not truncated)
};

// Helper function to get text width for a substring
int getTextWidth(const char* text, uint32_t length);

// Find the next word boundary (space, newline, or end of content)
const char* findNextWordBoundary(const char* content, const char* startPos);

// Layout a single line of text, returning the character end position
uint32_t layoutSingleLine(const char* content, uint32_t startPos, uint32_t maxWidth, TextLine* lineOut);

// Layout an entire page of text with proper word wrapping and paragraph handling
PageLayout layoutPage(const char* content, uint32_t startPos, uint32_t contentLength, uint32_t maxWidth, uint32_t maxLines);

// Find the last word boundary before a given position to avoid breaking words
// Prioritizes paragraph breaks, then sentence ends, then regular spaces
uint32_t findWordBoundary(const char* content, uint32_t startPos, uint32_t desiredEnd);

// Calculate how many characters actually fit visually on a page using the layout engine
uint32_t calculateVisualPageBreak(const char* content, uint32_t startPos, uint32_t totalLength);

// Smart pagination that respects paragraph and sentence boundaries
uint32_t calculateSmartPageBreak(const char* content, uint32_t startPos, uint32_t totalLength);

#endif