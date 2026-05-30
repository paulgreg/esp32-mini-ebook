// Display functions implementation for ESP32 mini ebook reader

#include "display.h"
#include "params.h"

// Global refresh mode variables
int g_refreshMode = DEFAULT_REFRESH_MODE;
int g_pageCounter = 0;
int g_bulkRefreshThreshold = BULK_REFRESH_THRESHOLD;
bool g_firstDisplay = true;  // Flag for first page after boot (defined in display.cpp)

// Draw UI text with right alignment
void drawUITextRightAlign(int x, int y, const char* text, int color) {
    display.setFont(&FONT_UI);
    display.setTextColor(color);
    int16_t tbx, tby; uint16_t tbw, tbh;
    display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
    display.setCursor(x - tbw, y);
    display.println(text);
}

// Draw UI text with center alignment
void drawUITextCenterAlign(int x, int y, const char* text, int color) {
    display.setFont(&FONT_UI);
    display.setTextColor(color);
    int16_t tbx, tby; uint16_t tbw, tbh;
    display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
    display.setCursor(x - (tbw / 2), y);
    display.println(text);
}

// Draw reading text with center alignment
void drawReadingTextCenterAlign(int x, int y, const char* text, int color) {
    display.setFont(&FONT_READING_10PT);
    display.setTextColor(color);
    int16_t tbx, tby; uint16_t tbw, tbh;
    display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
    display.setCursor(x - (tbw / 2), y);
    display.println(text);
}

// Display error message
void displayError(const char* text) {
    int x = 0;
    int y = display.height() - 20;
    int w = display.width() / 2;
    int h = 20;
    display.setFont(&FONT_UI);
    display.setTextColor(GxEPD_RED);

    display.setPartialWindow(x, y, w, h);
    display.firstPage();
    do
    {
        display.fillScreen(GxEPD_WHITE);
        display.setCursor(x + 5, y + 12);
        display.print(text);
    } while (display.nextPage());
}

// Draw page header with title
void drawPageHeader(const char* title) {
    display.setFont(&FONT_UI);
    display.setTextColor(GxEPD_BLACK);
    // Header title is centered at y=15 with 15px of space below for separator
    drawUITextCenterAlign(display.width() / 2, 15, title, GxEPD_BLACK);
}

// Draw page footer with text
void drawPageFooter(const char* text) {
    display.setFont(&FONT_READING_9PT);
    display.setTextColor(GxEPD_BLACK);

    // Calculate proper footer position
    int16_t tbx, tby; uint16_t tbw, tbh;
    display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
    display.setCursor(display.width() - tbw - MARGIN, display.height() - tbh / 2);
    display.print(text);
}

// Get line height for a specific font
int getLineHeightForFont(const GFXfont* font) {
    // Get font metrics to calculate proper line height
    int16_t tbx, tby; uint16_t tbw, tbh;
    display.getTextBounds("A", 0, 0, &tbx, &tby, &tbw, &tbh);
    return tbh * 1.4; // Add more padding for better readability
}

// Display reading text with proper word wrapping
void displayReadingText(const char* text, int x, int y, int maxWidth) {
    display.setFont(&FONT_READING_10PT);
    display.setTextColor(GxEPD_BLACK);
    
    // Use proper line height calculation
    int lineHeight = getLineHeightForFont(&FONT_READING_10PT);
    
    int currentX = x;
    int currentY = y;
    
    const char* ptr = text;
    const char* lineStart = ptr;
    
    while (*ptr && currentY < display.height() - 15) { // Stop 15px from bottom for footer
    
        // Find next space or end of string for word wrapping
        const char* space = strchr(ptr, ' ');
        const char* newline = strchr(ptr, '\n');
        
        const char* wordEnd = ptr;
        if (space && newline) {
            wordEnd = std::min(space, newline);
        } else if (space) {
            wordEnd = space;
        } else if (newline) {
            wordEnd = newline;
        } else {
            wordEnd = ptr + strlen(ptr);
        }
        
        // Measure the word/segment
        char word[wordEnd - ptr + 1];
        strncpy(word, ptr, wordEnd - ptr);
        word[wordEnd - ptr] = '\0';
        
        int16_t tbx, tby; uint16_t tbw, tbh;
        display.getTextBounds(word, 0, 0, &tbx, &tby, &tbw, &tbh);
        
        // Check if word fits on current line
        if (currentX == x && tbw > maxWidth) {
            // Single word too long for line - force it anyway
            display.setCursor(currentX, currentY);
            display.print(word);
            currentY += lineHeight;
            currentX = x;
            ptr = wordEnd + 1;
            lineStart = ptr;
            continue;
        }
        
        if (currentX + tbw > maxWidth && ptr != lineStart) {
            // Word doesn't fit, move to next line
            currentY += lineHeight;
            currentX = x;
            
            // Check if we need to handle paragraph breaks
            if (*lineStart == '\n') {
                currentY += lineHeight * 0.5; // Extra space for paragraph
                lineStart++;
            }
        }
        
        // Draw the word/segment
        display.setCursor(currentX, currentY);
        display.print(word);
        currentX += tbw + 6; // space between words
        
        ptr = wordEnd + 1;
        
        // Handle newlines
        if (wordEnd == newline) {
            currentY += lineHeight;
            currentX = x;
            lineStart = ptr;
            
            // Check for paragraph break (double newline)
            if (*ptr == '\n') {
                currentY += lineHeight * 0.5; // Extra space for paragraph
                ptr++;
                lineStart = ptr;
            }
        }
    }
}

// Display test page with sample content
void displayTestPage() {
    display.setFullWindow();
    display.firstPage();
    do
    {
        display.fillScreen(GxEPD_WHITE);
  
        // Draw header with UI font
        drawPageHeader("E-Book Reader");
  
        // Add separator line
        display.drawFastHLine(10, 20, display.width() - 20, GxEPD_BLACK);
  
        // Draw sample text with reading font - improved layout
        // Using hex-escaped accented characters for proper display
        const char* sampleText = "The quick brown fox jumps over the lazy dog. This is a test of the text wrapping functionality.\n\nThis should be a new paragraph with proper spacing. The text should wrap correctly and not overlap with the footer. - TEST accents \xC9\xe9\xC8\xe8 \xCA\xea \xC7\xe7 Spanish: \xD1\xf1 \xBF\xA1";
  
        // Start text with proper margins and spacing (below header)
        displayReadingText(sampleText, MARGIN, HEADER_HEIGHT + 10, display.width() - MARGIN);
  
        // Draw footer at the very bottom with UI font
        drawPageFooter("100 %");
  
    } while (display.nextPage());
}

// Clear the display
void clearDisplay() {
    display.setFullWindow();
    display.firstPage();
    do
    {
        display.fillScreen(GxEPD_WHITE);
    } while (display.nextPage());
}

// Refresh control functions
void setRefreshMode(int mode) {
    g_refreshMode = mode;
    Serial.print("REFRESH MODE SET: ");
    Serial.println(mode == REFRESH_PARTIAL_WINDOW ? "PARTIAL" : "FULL");
}

void forceFullRefresh() {
    g_refreshMode = REFRESH_FULL_WINDOW;
    g_pageCounter = 0;
    Serial.println("FORCE FULL REFRESH");
}

int getPageCounter() {
    return g_pageCounter;
}

// Initialize display for boot - force full refresh on first display
void initDisplayForBoot() {
    g_refreshMode = DEFAULT_REFRESH_MODE;  // Start with partial mode
    g_pageCounter = 0;
    g_firstDisplay = true;  // Force full refresh on first page
    Serial.println("INITIALIZE DISPLAY FOR BOOT - FULL REFRESH ON FIRST PAGE");
}