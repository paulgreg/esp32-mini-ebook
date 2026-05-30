// Pagination functions implementation
#include "pagination.h"
#include <cctype>

// Helper function to get text width for a substring
int getTextWidth(const char* text, uint32_t length) {
    int16_t tbx, tby; uint16_t tbw, tbh;
    // Create temporary buffer for the substring
    char tempBuffer[length + 1];
    strncpy(tempBuffer, text, length);
    tempBuffer[length] = '\0';
    
    display.getTextBounds(tempBuffer, 0, 0, &tbx, &tby, &tbw, &tbh);
    return tbw;
}

// Find the next word boundary (space, newline, or end of content)
const char* findNextWordBoundary(const char* content, const char* startPos) {
    if (!startPos || !*startPos) {
        return nullptr;
    }
    
    // Look for space, tab, or newline
    const char* space = strchr(startPos, ' ');
    const char* tab = strchr(startPos, '\t');
    const char* newline = strchr(startPos, '\n');
    
    const char* result = nullptr;
    
    if (space && (!result || space < result)) result = space;
    if (tab && (!result || tab < result)) result = tab;
    if (newline && (!result || newline < result)) result = newline;
    
    return result;
}

// Layout a single line of text, returning the character end position
uint32_t layoutSingleLine(const char* content, uint32_t startPos, uint32_t maxWidth, TextLine* lineOut) {
    uint32_t currentPos = startPos;
    uint32_t lineStart = startPos;
    int currentWidth = 0;
    bool isParagraphStart = false;
    
    // Check if this line starts with a paragraph break (double newline)
    if (startPos >= 2 && 
        content[startPos - 1] == '\n' && 
        content[startPos - 2] == '\n') {
        isParagraphStart = true;
    }
    
    while (currentPos < strlen(content)) {
        // Find next word boundary
        const char* wordBoundary = findNextWordBoundary(content + currentPos, content + currentPos);
        
        if (!wordBoundary) {
            // No more word boundaries, take the rest of the content
            wordBoundary = content + strlen(content);
        }
        
        // Calculate word length
        uint32_t wordLength = wordBoundary - (content + currentPos);
        
        // Check if this is just whitespace
        if (wordLength == 1 && (*wordBoundary == ' ' || *wordBoundary == '\t' || *wordBoundary == '\n')) {
            // Skip single whitespace characters
            currentPos++;
            continue;
        }
        
        // Measure word width
        int wordWidth = getTextWidth(content + currentPos, wordLength);
        
        // Check if word fits on current line
        if (currentWidth == 0) {
            // First word on line, always fits
            currentWidth = wordWidth;
            currentPos += wordLength;
        } else if (currentWidth + 6 + wordWidth <= maxWidth) {
            // Word fits with space
            currentWidth += 6 + wordWidth;
            currentPos += wordLength;
        } else {
            // Word doesn't fit, end this line
            break;
        }
        
        // Handle newlines
        if (*wordBoundary == '\n') {
            currentPos++; // Skip the newline
            
            // Check for paragraph break (double newline)
            if (currentPos < strlen(content) && content[currentPos] == '\n') {
                currentPos++; // Skip second newline
                break; // End line at paragraph break
            }
            break; // End line at single newline
        }
        
        // Skip whitespace after word
        if (currentPos < strlen(content) && (content[currentPos] == ' ' || content[currentPos] == '\t')) {
            currentPos++;
        }
    }
    
    // Fill in the line structure
    if (lineOut) {
        lineOut->charStart = lineStart;
        lineOut->charEnd = currentPos;
        lineOut->width = currentWidth;
        lineOut->isParagraphStart = isParagraphStart;
    }
    
    return currentPos;
}

// Layout an entire page of text with proper word wrapping and paragraph handling
PageLayout layoutPage(const char* content, uint32_t startPos, uint32_t contentLength, uint32_t maxWidth, uint32_t maxLines) {
    PageLayout layout;
    layout.contentStart = startPos;
    layout.lineCount = 0;
    layout.complete = true;
    
    uint32_t currentPos = startPos;
    uint32_t lineStart = startPos;
    
    Serial.print("LAYOUT PAGE: Starting at position ");
    Serial.print(startPos);
    Serial.print(", maxWidth=");
    Serial.print(maxWidth);
    Serial.print(", maxLines=");
    Serial.println(maxLines);
    
    while (layout.lineCount < maxLines && currentPos < contentLength) {
        TextLine line;
        uint32_t lineEnd = layoutSingleLine(content, currentPos, maxWidth, &line);
        
        // Safety check: ensure we make progress
        if (lineEnd <= currentPos) {
            lineEnd = currentPos + 1;
        }
        
        // Store the line
        layout.lines[layout.lineCount] = line;
        layout.lineCount++;
        
        Serial.print("  Line ");
        Serial.print(layout.lineCount);
        Serial.print(": start=");
        Serial.print(line.charStart);
        Serial.print(", end=");
        Serial.print(line.charEnd);
        Serial.print(", width=");
        Serial.print(line.width);
        Serial.print(", paraStart=");
        Serial.println(line.isParagraphStart ? "yes" : "no");
        
        currentPos = lineEnd;
        
        // Check if we've reached the end of content
        if (currentPos >= contentLength) {
            break;
        }
    }
    
    // Determine if page is complete or truncated
    if (currentPos < contentLength && layout.lineCount >= maxLines) {
        layout.complete = false;
    }
    
    layout.contentEnd = currentPos;
    
    Serial.print("LAYOUT RESULT: ");
    Serial.print(layout.lineCount);
    Serial.print(" lines, content from ");
    Serial.print(layout.contentStart);
    Serial.print(" to ");
    Serial.print(layout.contentEnd);
    Serial.print(", ");
    Serial.println(layout.complete ? "complete" : "truncated");
    
    return layout;
}

// Find the last word boundary before a given position to avoid breaking words
// Prioritizes paragraph breaks, then sentence ends, then regular spaces
uint32_t findWordBoundary(const char* content, uint32_t startPos, uint32_t desiredEnd) {
    // Don't break if we're at the end or start
    if (desiredEnd <= startPos || desiredEnd == 0) {
        return desiredEnd;
    }
    
    // Work backwards from desired end to find best break point
    uint32_t pos = desiredEnd;
    
    while (pos > startPos) {
        // Check for paragraph break (double newline)
        if (pos > startPos + 1 &&
            content[pos-1] == '\n' &&
            content[pos-2] == '\n') {
            Serial.println("WORD BOUNDARY: Found paragraph break");
            return pos;
        }
        
        // Check for sentence end (punctuation followed by space/capital)
        if (pos > startPos + 2 &&
            (content[pos-1] == ' ' || content[pos-1] == '\n' || content[pos-1] == '\t') &&
            (content[pos-2] == '.' || content[pos-2] == '!' || content[pos-2] == '?') &&
            pos < strlen(content) && isupper(content[pos])) {
            Serial.println("WORD BOUNDARY: Found sentence break");
            return pos;
        }
        
        // Check for regular whitespace
        if (content[pos-1] == ' ' || content[pos-1] == '\n' || content[pos-1] == '\t') {
            Serial.println("WORD BOUNDARY: Found regular space");
            return pos;
        }
        
        pos--;
    }
    
    // If no whitespace found, we have to break at desired position (very long word)
    Serial.println("WORD BOUNDARY: No whitespace found, breaking at desired position");
    return desiredEnd;
}

// Calculate how many characters actually fit visually on a page using the layout engine
uint32_t calculateVisualPageBreak(const char* content, uint32_t startPos, uint32_t totalLength) {
    int contentWidth = CONTENT_AREA_WIDTH;
    int maxLines = MAX_LINES_PER_PAGE;
    
    Serial.print("VISUAL PAGINATION: contentWidth=");
    Serial.print(contentWidth);
    Serial.print(", maxLines=");
    Serial.print(maxLines);
    Serial.print(", starting at position ");
    Serial.println(startPos);
    
    // Use the layout engine to determine the actual break
    PageLayout layout = layoutPage(content, startPos, totalLength, contentWidth, maxLines);
    
    uint32_t result = layout.contentEnd;
    
    Serial.print("VISUAL BREAK: Final position=");
    Serial.print(result);
    Serial.print(", total characters=");
    Serial.print(result - startPos);
    Serial.print(", lines=");
    Serial.print(layout.lineCount);
    Serial.println();
    
    return result;
}

// Smart pagination that respects paragraph and sentence boundaries
uint32_t calculateSmartPageBreak(const char* content, uint32_t startPos, uint32_t totalLength) {
    uint32_t visualBreak = calculateVisualPageBreak(content, startPos, totalLength);
    
    // Check if we're breaking in the middle of a paragraph
    bool inParagraph = false;
    uint32_t paragraphStart = startPos;
    
    for (uint32_t i = startPos; i < visualBreak && i < totalLength; i++) {
        if (content[i] == '\n') {
            if (i > startPos && content[i-1] == '\n') {
                // Found paragraph break
                paragraphStart = i + 1;
            }
        }
    }
    
    // If we're in the middle of a paragraph, try to find a better break
    if (paragraphStart < visualBreak) {
        // See if we can include the whole paragraph without overflowing too much
        uint32_t paragraphEnd = visualBreak;
        while (paragraphEnd < totalLength &&
               !(content[paragraphEnd] == '\n' && content[paragraphEnd-1] == '\n')) {
            paragraphEnd++;
        }
        
        // If paragraph isn't too long, include it whole
        if (paragraphEnd - startPos < VISUAL_PAGE_CHARACTER_LIMIT * 1.5) {
            Serial.print("SMART BREAK: Extending to include full paragraph, new end: ");
            Serial.println(paragraphEnd);
            return paragraphEnd;
        }
    }
    
    return visualBreak;
}