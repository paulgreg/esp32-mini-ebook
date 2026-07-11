// Book display functions for ESP32 mini ebook reader
// Handles book content display, title extraction, and page rendering

#ifndef BOOK_DISPLAY_H
#define BOOK_DISPLAY_H

#include "display.h"
#include "pagination.h"
#include "storage.h"

// Extract book title from content metadata
const char* extractBookTitle(const char* content);

// Calculate progression percentage
int calculateProgressionPercentage(uint32_t currentPosition, uint32_t totalLength);

// Display a single page of book content
// Returns the actual end position after word boundary adjustment
uint32_t displayBookPage(const char* bookTitle, const char* content, uint32_t startPosition, uint32_t pageLength, uint32_t totalLength);

// Navigate to next page
void nextPage();

// Navigate to previous page
void prevPage();

// Main book display loop with button-controlled page turning
void displayBookContent();

#endif