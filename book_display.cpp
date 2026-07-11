// Book display functions implementation
#include "book_display.h"
#include "params.h"
#include "display.h"
#include <cctype> // For isupper function
#include <cstring> // For strlen, strncmp, strchr

// Extract book title from content metadata
 const char* extractBookTitle(const char* content, uint32_t contentLen) {
   static char title[64];
   title[0] = '\0';
   
   Serial.println("DEBUG extractBookTitle: START");
   Serial.print("DEBUG contentLen: ");
   Serial.println(contentLen);
   
   // Check first 2 lines for metadata (TITLE= or AUTHOR= format)
   const char* ptr = content;
   
   // Get first line (just the full line including newline, then we'll parse)
   const char* firstLineEnd = strchr(ptr, '\n');
   const char* firstLine = ptr;
   
   // Get second line
   const char* secondLine = NULL;
   if (firstLineEnd) {
     ptr = firstLineEnd + 1;
     secondLine = ptr;
   }
   
   // Parse first line for TITLE=
   if (strlen(firstLine) >= 7 && strncmp(firstLine, "TITLE=", 6) == 0) {
     Serial.println("DEBUG: Found TITLE= in first line");
     const char* titleStart = firstLine + 6;
     const char* titleEnd = strchr(titleStart, '\n');
     if (!titleEnd && strchr(titleStart, ';')) titleEnd = strchr(titleStart, ';');
     
     Serial.print("DEBUG titleStart: '");
     Serial.println(titleStart);
     Serial.print("DEBUG titleEnd: ");
     Serial.println(titleEnd);
     
     if (titleEnd) {
       size_t length = static_cast<size_t>(titleEnd - titleStart);
       size_t maxLen = sizeof(title) - 1;
       length = std::min(length, maxLen);
       
       strncpy(title, titleStart, length);
       title[length] = '\0';
       
       Serial.print("DEBUG after strncpy: '");
       Serial.println(title);
       
       // Trim trailing whitespace
       while (length > 0 && (title[length - 1] == ' ' || title[length - 1] == '\t' || title[length - 1] == '\r')) {
         title[length - 1] = '\0';
         length--;
       }
       
       Serial.print("DEBUG after trim: '");
       Serial.println(title);
       
       if (title[0] != '\0') {
         Serial.println("DEBUG extractBookTitle: Returning title");
         return title;
       }
     }
   }
   
   // Parse second line for TITLE= or AUTHOR=
   if (secondLine) {
     if (strlen(secondLine) >= 7 && strncmp(secondLine, "TITLE=", 6) == 0) {
       Serial.println("DEBUG: Found TITLE= in second line");
       const char* titleStart = secondLine + 6;
       const char* titleEnd = strchr(titleStart, '\n');
       if (!titleEnd && strchr(titleStart, ';')) titleEnd = strchr(titleStart, ';');
       
       if (titleEnd) {
         size_t length = static_cast<size_t>(titleEnd - titleStart);
         size_t maxLen = sizeof(title) - 1;
         length = std::min(length, maxLen);
         
         strncpy(title, titleStart, length);
         title[length] = '\0';
         
         // Trim trailing whitespace
         while (length > 0 && (title[length - 1] == ' ' || title[length - 1] == '\t' || title[length - 1] == '\r')) {
           title[length - 1] = '\0';
           length--;
         }
         
         if (title[0] != '\0') {
           Serial.println("DEBUG extractBookTitle: Returning title from second line");
           return title;
         }
       }
     }
     else if (strlen(secondLine) >= 8 && strncmp(secondLine, "AUTHOR=", 7) == 0) {
       // If second line is AUTHOR, check first line for TITLE
       Serial.println("DEBUG: Found AUTHOR= in second line");
       if (strlen(firstLine) >= 7 && strncmp(firstLine, "TITLE=", 6) == 0) {
         Serial.println("DEBUG: Checking first line for TITLE=");
         const char* titleStart = firstLine + 6;
         const char* titleEnd = strchr(titleStart, '\n');
         if (!titleEnd && strchr(titleStart, ';')) titleEnd = strchr(titleStart, ';');
         
         if (titleEnd) {
           size_t length = static_cast<size_t>(titleEnd - titleStart);
           size_t maxLen = sizeof(title) - 1;
           length = std::min(length, maxLen);
           
           strncpy(title, titleStart, length);
           title[length] = '\0';
           
           // Trim trailing whitespace
           while (length > 0 && (title[length - 1] == ' ' || title[length - 1] == '\t' || title[length - 1] == '\r')) {
             title[length - 1] = '\0';
             length--;
           }
           
           if (title[0] != '\0') {
             Serial.println("DEBUG extractBookTitle: Returning title from first line");
             return title;
           }
         }
       }
     }
   }
   
   Serial.println("DEBUG extractBookTitle: Returning Unknown Book");
   return "Unknown Book";
 }

// Display a single page of book content
// Returns the actual end position after word boundary adjustment
uint32_t displayBookPage(const char* bookTitle, const char* content, uint32_t startPosition, uint32_t pageLength, uint32_t totalLength) {
  // Use the layout engine to determine the exact page break
  PageLayout layout = layoutPage(content, startPosition, totalLength, CONTENT_AREA_WIDTH, MAX_LINES_PER_PAGE);
  
  uint32_t actualEnd = layout.contentEnd;
  uint32_t actualPageLength = actualEnd - startPosition;
  
  // Ensure we have at least some content (minimum 50 characters or whatever fits)
  if (actualPageLength < 50 && startPosition + 50 < totalLength) {
      PageLayout minLayout = layoutPage(content, startPosition, totalLength, CONTENT_AREA_WIDTH, 1);
      actualEnd = minLayout.contentEnd;
      actualPageLength = actualEnd - startPosition;
  }
  
 // Extract page content
   const char* pageContent = content + startPosition;
   
 // Create a temporary buffer for the page content (use heap allocation)
  char* pageBuffer = new char[actualPageLength + 1];
  strncpy(pageBuffer, pageContent, actualPageLength);
  pageBuffer[actualPageLength] = '\0';
  
  // DEBUG: Output pagination information
  Serial.print("PAGINATION: start=");
  Serial.print(startPosition);
  Serial.print(", layoutEnd=");
  Serial.print(layout.contentEnd);
  Serial.print(", actualEnd=");
  Serial.print(actualEnd);
  Serial.print(", length=");
  Serial.print(actualPageLength);
  Serial.print(", lines=");
  Serial.print(layout.lineCount);
  Serial.print(", content='");
  // Show first 60 characters of page content
  for (uint32_t i = 0; i < std::min(actualPageLength, 60UL); i++) {
      char c = pageContent[i];
      if (c == '\n') Serial.print("\\n");
      else if (c == '\r') Serial.print("\\r");
      else if (c == '\t') Serial.print("\\t");
      else Serial.print(c);
  }
  Serial.println("...'");
  
  Serial.print("DISPLAY BUFFER: '");
  for (uint32_t i = 0; i < std::min(actualPageLength, 150UL); i++) {
      char c = pageBuffer[i];
      if (c == '\n') Serial.print("\\n");
      else if (c == '\r') Serial.print("\\r");
      else if (c == '\t') Serial.print("\\t");
      else Serial.print(c);
  }
  Serial.println("...'\n");
 
  // Always use full refresh
  Serial.println("REFRESH MODE: FULL");
  Serial.println("  Setting full window");
  display.setFullWindow();
  
  extern bool g_firstDisplay;
  // Reset first display flag after first page
  if (g_firstDisplay) {
      g_firstDisplay = false;
  }
  
  // Draw separator line (always needed for full refresh)
  display.drawFastHLine(10, 20, display.width() - 20, GxEPD_BLACK);
  
  display.firstPage();
  do
  {
    display.fillScreen(GxEPD_WHITE);
  
    // Always draw header (same for all pages)
    drawPageHeader(bookTitle);
  
    // Separator line (always drawn for full refresh)
  
    // Draw the page content - always draw text (it's in the partial window)
    Serial.println("  Drawing text content");
    displayReadingText(pageBuffer, MARGIN, HEADER_HEIGHT + 10, display.width() - MARGIN);
  
    // Calculate and draw progression percentage
    int percentage = calculateProgressionPercentage(startPosition + actualPageLength, totalLength);
    char progressText[16];
    snprintf(progressText, sizeof(progressText), "%d %%", percentage);
    drawPageFooter(progressText);
  
  } while (display.nextPage());
  
  // Clean up heap allocation
  delete[] pageBuffer;
  
  return actualEnd;
}

// Calculate progression percentage
int calculateProgressionPercentage(uint32_t currentPosition, uint32_t totalLength) {
  if (totalLength == 0) return 0;
  return static_cast<int>((currentPosition * 100) / totalLength);
}

// Global variables for book state
static char* g_bookContent = nullptr;
static uint32_t g_bytesRead = 0;
static uint32_t g_currentPosition = 0;
static const char* g_bookTitle = nullptr;
static const char* g_bookFilename = nullptr;

// Navigate to next page
void nextPage() {
  if (!g_bookContent || g_currentPosition >= g_bytesRead) return;

  // Full refresh is now always used
  
  uint32_t nextPosition = displayBookPage(g_bookTitle, g_bookContent, g_currentPosition, VISUAL_PAGE_CHARACTER_LIMIT, g_bytesRead);
  
  // Save position before updating
  saveReadingPosition(g_bookFilename, nextPosition);
  
  g_currentPosition = nextPosition;
  
  // Wrap around to beginning if we reach the end
  if (g_currentPosition >= g_bytesRead) {
    g_currentPosition = 0;
  }
}

// Navigate to previous page
void prevPage() {
  if (!g_bookContent || g_currentPosition == 0) return;

  // Full refresh is now always used
  
  // Find the start of the previous page
  uint32_t prevPosition = 0;
  uint32_t testPosition = 0;
  
  // Simple approach: go back 2 pages worth of characters
  uint32_t backAmount = VISUAL_PAGE_CHARACTER_LIMIT * 2;
  if (g_currentPosition > backAmount) {
    testPosition = g_currentPosition - backAmount;
  }
  
  // Use layout engine to find a proper page break
  PageLayout layout = layoutPage(g_bookContent, testPosition, g_bytesRead, CONTENT_AREA_WIDTH, MAX_LINES_PER_PAGE);
  prevPosition = layout.contentStart;
  
  // Ensure we don't go before metadata
  uint32_t metadataEnd = 0;
  const char* separator = strstr(g_bookContent, "---");
  if (separator) {
    metadataEnd = (uint32_t)(separator - g_bookContent) + 4;
  } else {
    metadataEnd = 40;
  }
  
  if (prevPosition < metadataEnd) {
    prevPosition = metadataEnd;
  }
  
  uint32_t displayPosition = displayBookPage(g_bookTitle, g_bookContent, prevPosition, VISUAL_PAGE_CHARACTER_LIMIT, g_bytesRead);
  
  // Save position before updating
  saveReadingPosition(g_bookFilename, displayPosition);
  
  g_currentPosition = displayPosition;
}

// Main book display loop with button-controlled page turning
void displayBookContent() {
  if (!isStorageAvailable()) {
    Serial.println("Storage not available, displaying test page");
    displayTestPage();
    return;
  }

  // Get available books
  BookInfo books[MAX_BOOKS];
  int bookCount = listAvailableBooks(books, MAX_BOOKS);
  
  if (bookCount == 0) {
    Serial.println("No books found, displaying test page");
    displayTestPage();
    return;
  }

  // Use the first book
  g_bookFilename = books[0].filename;
  Serial.print("Displaying book: ");
  Serial.println(g_bookFilename);

  // Read the entire book content
  File file = LittleFS.open(g_bookFilename, "r");
  if (!file) {
    Serial.println("Failed to open book file");
    displayTestPage();
    return;
  }

  size_t fileSize = file.size();
  file.close();

  Serial.print("Book file size: ");
  Serial.print(fileSize);
  Serial.println(" bytes");

  // Allocate buffer for book content
  const size_t MAX_BOOK_BUFFER = 16384; // 16KB buffer
  g_bookContent = new char[MAX_BOOK_BUFFER + 1];
  
  if (!g_bookContent) {
    Serial.println("Failed to allocate memory for book content");
    displayTestPage();
    return;
  }
  
  // Initialize display for boot - force full refresh on first page
  initDisplayForBoot();

  if (!readBookContent(g_bookFilename, g_bookContent, MAX_BOOK_BUFFER, &g_bytesRead)) {
    Serial.println("Failed to read book content");
    delete[] g_bookContent;
    g_bookContent = nullptr;
    displayTestPage();
    return;
  }

  g_bookContent[g_bytesRead] = '\0';
  Serial.print("Read ");
  Serial.print(g_bytesRead);
  Serial.println(" bytes of book content");

  // Extract book title
  g_bookTitle = extractBookTitle(g_bookContent, g_bytesRead);
  Serial.print("Extracted book title: ");
  Serial.println(g_bookTitle);

  // Set up pagination - skip metadata
  const char* separator = strstr(g_bookContent, "---");
  if (separator) {
    g_currentPosition = (uint32_t)(separator - g_bookContent) + 4;
    Serial.print("DEBUG: SKIPPED METADATA: Starting at position ");
    Serial.println(g_currentPosition);
  } else {
    g_currentPosition = 40;
  }
  
  // Load saved position
  uint32_t savedPosition = 0;
  loadReadingPosition(g_bookFilename, &savedPosition);
  if (savedPosition > g_currentPosition && savedPosition < g_bytesRead) {
    g_currentPosition = savedPosition;
    Serial.print("LOADED SAVED POSITION: ");
    Serial.println(savedPosition);
  }
  
  // Display first page
  nextPage();
}