// use Board "ESP32 Dev Module" to build with Arduino IDE

#include <GxEPD2_BW.h>
#include <GxEPD2_3C.h>

GxEPD2_3C<GxEPD2_270c, GxEPD2_270c::HEIGHT> display(GxEPD2_270c(/*CS=*/ 15, /*DC=*/ 27, /*RST=*/ 26, /*BUSY=*/ 25));

// Screen used
#include "bitmaps/Bitmaps3c176x264.h" // 2.7"  b/w/r

#include "params.h"
#include "display.h"
#include "storage.h"
#include "pagination.h"
#include "book_display.h"
#include "driver/gpio.h"
#include <cstring> // For strstr, strchr, etc.
#include <algorithm> // For min function

// Storage test function
void testStorageSystem() {
  if (!isStorageAvailable()) {
    Serial.println("Storage not available, skipping test");
    return;
  }

  Serial.println("Testing storage system...");

  // Test 1: List available books
  BookInfo books[MAX_BOOKS];
  int bookCount = listAvailableBooks(books, MAX_BOOKS);
  Serial.print("Found books: ");
  Serial.println(bookCount);

  for (int i = 0; i < bookCount; i++) {
    Serial.print("  Book ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(books[i].title);
    Serial.print(" (pos: ");
    Serial.print(books[i].position);
    Serial.println(")");
  }

  // Test 2: Try to read first book content
  if (bookCount > 0) {
    Serial.println("\nReading first book content:");
    Serial.print("Attempting to read: ");
    Serial.println(books[0].filename);
    
    char buffer[512];
    uint32_t bytesRead;
    if (readBookContent(books[0].filename, buffer, sizeof(buffer), &bytesRead)) {
      Serial.print("Successfully read ");
      Serial.print(bytesRead);
      Serial.println(" bytes:");
      Serial.println("---");
      // Show first 200 characters
      uint32_t displayLength = (bytesRead > 200) ? 200 : bytesRead;
      for (uint32_t i = 0; i < displayLength; i++) {
        Serial.print(buffer[i]);
      }
      if (bytesRead > 200) {
        Serial.print("... (");
        Serial.print(bytesRead - 200);
        Serial.println(" more bytes)");
      }
      Serial.println("---");
    } else {
      Serial.println("Failed to read book content");
    }
  }

  // Test 3: Get last read book
  char lastBook[64];
  if (getLastReadBook(lastBook, sizeof(lastBook))) {
    Serial.print("Last read book: ");
    Serial.println(lastBook);
  } else {
    Serial.println("No last read book found");
  }

  // Test 4: Storage info
  size_t totalBytes, usedBytes;
  getStorageInfo(&totalBytes, &usedBytes);
  Serial.print("Storage: ");
  Serial.print(usedBytes);
  Serial.print("/");
  Serial.print(totalBytes);
  Serial.println(" bytes used");

  Serial.println("Storage test complete");
}

void sleep(uint64_t duration) {
  uint64_t start = millis();
  while (millis() - start < duration) {
    delay(100);
  }
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(2000);
  while(!Serial) {}
  Serial.println("mini-ebook");
  
  // Initialize storage system
  if (!initStorage()) {
    Serial.println("Warning: Storage initialization failed");
    displayError("Storage Error");
    delay(2000);
  }
  
  // Initialize buttons
  pinMode(BUTTON_NEXT_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PREV_PIN, INPUT_PULLUP);
  pinMode(BUTTON_MENU_PIN, INPUT_PULLUP);

  display.init(115200);
  // *** special handling for Waveshare ESP32 Driver board *** //
  SPI.end(); // release standard SPI pins, e.g. SCK(18), MISO(19), MOSI(23), SS(5)
  //SPI: void begin(int8_t sck=-1, int8_t miso=-1, int8_t mosi=-1, int8_t ss=-1);
  SPI.begin(13, 12, 14, 15); // map and init SPI pins SCK(13), MISO(12), MOSI(14), SS(15)
  // *** end of special handling for Waveshare ESP32 Driver board *** //
  
  display.setRotation(1);
}

void loop() {
  if (gpio_get_level(BUTTON_PREV_PIN) == 0) {
    delay(BUTTON_DEBOUNCE_DELAY_MS);
    if (gpio_get_level(BUTTON_PREV_PIN) == 0) {
      Serial.println("prev page pressed");
      prevPage();
      displayBookContent();
    }
  }

  if (gpio_get_level(BUTTON_NEXT_PIN) == 0) {
    delay(BUTTON_DEBOUNCE_DELAY_MS);
    if (gpio_get_level(BUTTON_NEXT_PIN) == 0) {
      Serial.println("next page pressed");
      nextPage();
      displayBookContent();
    }
  }

  if (gpio_get_level(BUTTON_MENU_PIN) == 0) {
    delay(BUTTON_DEBOUNCE_DELAY_MS);
    if (gpio_get_level(BUTTON_MENU_PIN) == 0) {
      Serial.println("menu button pressed");
    }
  }
  delay(10); // Small delay to reduce CPU usage
}

