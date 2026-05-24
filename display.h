// Font includes - using Roboto fonts for better readability
#include "Fonts/RobotoRegular_euro9pt8b.h"  // Main reading font - 9pt
#include "Fonts/RobotoRegular_euro10pt8b.h" // Main reading font - 10pt
#include "Fonts/RobotoBold_euro10pt8b.h"    // UI/Title font - 10pt bold
#include <algorithm> // For min function
#include <cstring>   // For strncpy, strlen, strchr

// Font definitions - note: font names use underscores
#define FONT_READING_9PT Roboto_Regular9pt8b   // Primary reading font (smaller)
#define FONT_READING_10PT Roboto_Regular10pt8b // Primary reading font (larger) 
#define FONT_UI Roboto_Bold10pt8b             // UI elements and headers

void drawUITextRightAlign(int x, int y, const char* text, int color) {
  display.setFont(&FONT_UI);
  display.setTextColor(color);
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
  display.setCursor(x - tbw, y);
  display.println(text);
}

void drawUITextCenterAlign(int x, int y, const char* text, int color) {
  display.setFont(&FONT_UI);
  display.setTextColor(color);
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
  display.setCursor(x - (tbw / 2), y);
  display.println(text);
}

void drawReadingTextCenterAlign(int x, int y, const char* text, int color) {
  display.setFont(&FONT_READING_10PT);
  display.setTextColor(color);
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
  display.setCursor(x - (tbw / 2), y);
  display.println(text);
}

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

void drawPageHeader(const char* title) {
  display.setFont(&FONT_UI);
  display.setTextColor(GxEPD_BLACK);
  drawUITextCenterAlign(display.width() / 2, 15, title, GxEPD_BLACK);
}

void drawPageFooter(const char* text) {
  display.setFont(&FONT_READING_9PT);
  display.setTextColor(GxEPD_BLACK);
  
  // Calculate proper footer position
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds(text, 0, 0, &tbx, &tby, &tbw, &tbh);
  display.setCursor(display.width() - tbw - MARGIN, display.height() - tbh / 2);
  display.print(text);
}

int getLineHeightForFont(const GFXfont* font) {
  // Get font metrics to calculate proper line height
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds("A", 0, 0, &tbx, &tby, &tbw, &tbh);
  return tbh * 1.4; // Add more padding for better readability
}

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
      wordEnd = min(space, newline);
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
    
    // Start text with proper margins and spacing
    displayReadingText(sampleText, MARGIN, 40, display.width() - MARGIN);
    
    // Draw footer at the very bottom with UI font
    drawPageFooter("100 %");
    
  } while (display.nextPage());
}

void clearDisplay() {
  display.setFullWindow();
  display.firstPage();
  do
  {
    display.fillScreen(GxEPD_WHITE);
  } while (display.nextPage());
}

/*
// Helper function to create hex-escaped strings for accented characters
// This mimics the server-side conversion for testing
const char* createHexEscapedString(const char* input) {
  static char result[512]; // Static buffer for the result
  result[0] = '\0';
  
  for (int i = 0; input[i] != '\0' && strlen(result) < sizeof(result) - 6; i++) {
    unsigned char charCode = (unsigned char)input[i];
    
    if (charCode > 127) {
      // Non-ASCII character - convert to \xNN format
      char hex[5];
      snprintf(hex, sizeof(hex), "\\x%02X", charCode);
      strcat(result, hex);
    } else {
      // ASCII character - add directly
      char temp[2] = {input[i], '\0'};
      strcat(result, temp);
    }
  }
  
  return result;
}*/

