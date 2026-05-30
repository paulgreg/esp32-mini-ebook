// Book display functions implementation
#include "book_display.h"
#include "params.h"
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
 
  // Check refresh mode
  int mode = g_refreshMode;
  bool forceFull = (mode == REFRESH_FULL_WINDOW || g_pageCounter >= g_bulkRefreshThreshold || g_firstDisplay);
  
  Serial.print("REFRESH MODE: ");
  Serial.println(forceFull ? "FULL" : "PARTIAL");
  
  // Set window mode based on refresh mode
  if (forceFull) {
    Serial.println("  Setting full window");
    display.setFullWindow();
    
    // If this is the first page, switch back to partial mode after this page
    if (g_firstDisplay) {
        Serial.println("  FIRST PAGE DONE - Switching to PARTIAL mode");
        g_firstDisplay = false;
        g_refreshMode = REFRESH_PARTIAL_WINDOW;
    }
  } else {
    Serial.print("  Setting partial window: ");
    Serial.print(display.width());
    Serial.print("x");
    Serial.print(PARTIAL_REFRESH_HEIGHT);
    Serial.println(" (main text + footer, excluding header)");
    // Partial refresh: main text area (y=HEADER_HEIGHT to bottom) + footer area
    // Excludes header (y=0 to y=HEADER_HEIGHT) since title is same for all pages
    display.setPartialWindow(0, /*HEADER_HEIGHT*/ 30, display.width(), PARTIAL_REFRESH_HEIGHT);
  }
  
  display.firstPage();
  do
  {
    display.fillScreen(GxEPD_WHITE);
  
    // Always draw header (same for all pages)
    drawPageHeader(bookTitle);
  
    // Separator line (only needed for full refresh)
    if (forceFull) {
        display.drawFastHLine(10, 20, display.width() - 20, GxEPD_BLACK);
    }
  
    // Draw the page content - always draw text (it's in the partial window)
    Serial.println("  Drawing text content");
    displayReadingText(pageBuffer, MARGIN, HEADER_HEIGHT + 10, display.width() - MARGIN);
  
    // Calculate and draw progression percentage
    int percentage = calculateProgressionPercentage(startPosition + actualPageLength, totalLength);
    char progressText[16];
    snprintf(progressText, sizeof(progressText), "%d %%", percentage);
    drawPageFooter(progressText);
  
  } while (display.nextPage());
  
  // Increment page counter
  g_pageCounter++;
  
  // Reset counter after bulk refresh threshold to allow cycling
  if (g_pageCounter >= g_bulkRefreshThreshold) {
    g_pageCounter = 0;
  }
  
  // Clean up heap allocation
  delete[] pageBuffer;
  
  return actualEnd;
}

// Calculate progression percentage
int calculateProgressionPercentage(uint32_t currentPosition, uint32_t totalLength) {
  if (totalLength == 0) return 0;
  return static_cast<int>((currentPosition * 100) / totalLength);
}

// Main book display loop with automatic page turning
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
  const char* bookFilename = books[0].filename;
  Serial.print("Displaying book: ");
  Serial.println(bookFilename);

  // Read the entire book content
  // First, get the file size to allocate appropriate buffer
  File file = LittleFS.open(bookFilename, "r");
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
   char* bookContent = new char[MAX_BOOK_BUFFER + 1];
   
   if (!bookContent) {
     Serial.println("Failed to allocate memory for book content");
     displayTestPage();
     return;
   }
  
  // Initialize display for boot - force full refresh on first page
  initDisplayForBoot();

  uint32_t bytesRead;
  if (!readBookContent(bookFilename, bookContent, MAX_BOOK_BUFFER, &bytesRead)) {
    Serial.println("Failed to read book content");
    delete[] bookContent;
    displayTestPage();
    return;
  }

  bookContent[bytesRead] = '\0';
   Serial.print("Read ");
   Serial.print(bytesRead);
   Serial.println(" bytes of book content");

   // Extract book title
   const char* bookTitle = extractBookTitle(bookContent, bytesRead);
   Serial.print("Extracted book title: ");
   Serial.println(bookTitle);

   // Set up pagination - skip first 2 lines (metadata)
    const uint32_t CHARACTER_PAGE_LENGTH = VISUAL_PAGE_CHARACTER_LIMIT; // ~245 chars
    uint32_t currentPosition = 0;
    
    // Calculate offset to skip first 2 lines (metadata)
    Serial.println("DEBUG: Calculating currentPosition");
    Serial.print("DEBUG: bookContent pointer: ");
    Serial.println((uint32_t)bookContent);
    
    const char* separator = strstr(bookContent, "---");
    Serial.print("DEBUG: separator pointer: ");
    Serial.println((uint32_t)separator);
    
    if (separator) {
         // Skip past ---\n as well (4 chars)
         currentPosition = (uint32_t)(separator - bookContent) + 4;
         Serial.print("DEBUG: SKIPPED METADATA: Starting at position ");
         Serial.println(currentPosition);
     } else {
         // Fallback: skip ~40 chars if no separator found
         currentPosition = 40;
     }
   int pageNumber = 0;

   // Initialize page counter for refresh mode
   g_pageCounter = 0;
   Serial.print("INITIALIZE REFRESH MODE: ");
   Serial.println(g_refreshMode == REFRESH_PARTIAL_WINDOW ? "PARTIAL" : "FULL");

     // Main display loop
     while (true) {
       pageNumber++;
       
       Serial.print("=== PAGE ");
       Serial.print(pageNumber);
       Serial.print(" ===\n");
       
       // Use the layout engine to determine the exact page break
       PageLayout layout = layoutPage(bookContent, currentPosition, bytesRead, CONTENT_AREA_WIDTH, MAX_LINES_PER_PAGE);
       
       uint32_t layoutEnd = layout.contentEnd;
       
       // Use smart pagination that respects content boundaries
       uint32_t smartBreak = calculateSmartPageBreak(bookContent, currentPosition, bytesRead);
      
      // For pagination, use the layout engine result but ensure reasonable bounds
      uint32_t actualEnd = layoutEnd;
      
      // Safety: ensure we always make progress (at least 1 character)
      if (actualEnd <= currentPosition) {
          actualEnd = currentPosition + 1;
      }
      
      // Safety: don't go past end of content
      if (actualEnd > bytesRead) {
          actualEnd = bytesRead;
      }
      
      // Safety: ensure reasonable page size
      uint32_t minPageSize = VISUAL_PAGE_CHARACTER_LIMIT / 2; // At least half a page
      uint32_t maxPageSize = VISUAL_PAGE_CHARACTER_LIMIT * 2; // At most double a page
      
      if (actualEnd - currentPosition < minPageSize && currentPosition + minPageSize < bytesRead) {
          actualEnd = currentPosition + minPageSize;
          Serial.print("PAGE SIZE ADJUSTMENT: Increased to minimum page size: ");
          Serial.println(actualEnd);
      } else if (actualEnd - currentPosition > maxPageSize) {
          actualEnd = currentPosition + maxPageSize;
          Serial.print("PAGE SIZE ADJUSTMENT: Decreased to maximum page size: ");
          Serial.println(actualEnd);
      }
      
      Serial.print("PAGE PLANNING: currentPos=");
      Serial.print(currentPosition);
      Serial.print(", layoutEnd=");
      Serial.print(layoutEnd);
      Serial.print(", smartBreak=");
      Serial.print(smartBreak);
      Serial.print(", actualEnd=");
      Serial.println(actualEnd);
      
      // Show what content we're about to display
      Serial.print("PAGE CONTENT PREVIEW: '");
      for (uint32_t i = 0; i < std::min(actualEnd - currentPosition, 100UL); i++) {
          char c = bookContent[currentPosition + i];
          if (c == '\n') Serial.print("\\n");
          else if (c == '\r') Serial.print("\\r");
          else if (c == '\t') Serial.print("\\t");
          else Serial.print(c);
      }
      Serial.println("...'\n");
      
      // Display current page
      uint32_t nextPosition = displayBookPage(bookTitle, bookContent, currentPosition, CHARACTER_PAGE_LENGTH, bytesRead);
      
      Serial.print("PAGE RESULT: Started at ");
      Serial.print(currentPosition);
      Serial.print(", ended at ");
      Serial.print(nextPosition);
      Serial.print(", advanced by ");
      Serial.print(nextPosition - currentPosition);
      Serial.println(" characters");
      
      // Print debug info
      Serial.print("PAGE COUNTER: ");
      Serial.print(g_pageCounter);
      Serial.print("/");
      Serial.println(g_bulkRefreshThreshold);
      
      currentPosition = nextPosition;
      
      // Wait for page turn delay
      unsigned int PAGE_TURN_DELAY_MS = 10;
      sleep(PAGE_TURN_DELAY_MS);
      
      // Wrap around to beginning if we reach the end (though we're ignoring this for now)
      if (currentPosition >= bytesRead) {
          currentPosition = 0;
      }
    }

  // Clean up
  delete[] bookContent;
}