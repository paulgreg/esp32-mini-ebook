// Storage system for ESP32 mini ebook reader
// Uses LittleFS for book content and Preferences for metadata

#ifndef STORAGE_H
#define STORAGE_H

#include <LittleFS.h>
#include <Preferences.h>
#include <cstring> // For strlen, strcmp, strncmp
#include <algorithm> // For min function

// Storage configuration
// Books are stored in root directory
#define MAX_BOOKS 10
#define MAX_FILENAME_LENGTH 31
#define MAX_BOOK_TITLE_LENGTH 31

// Book metadata structure
struct BookInfo {
    char filename[MAX_FILENAME_LENGTH];
    char title[MAX_BOOK_TITLE_LENGTH];
    uint32_t position;  // Last read character position
};

// Function declarations (implementation in storage.cpp)
bool initStorage();
bool saveReadingPosition(const char* bookFilename, uint32_t position);
bool loadReadingPosition(const char* bookFilename, uint32_t* position);
bool getLastReadBook(char* filename, size_t bufferSize);
int listAvailableBooks(BookInfo* books, int maxBooks);
bool readBookContent(const char* bookFilename, char* buffer, size_t bufferSize, uint32_t* bytesRead);
bool isStorageAvailable();
void getStorageInfo(size_t* totalBytes, size_t* usedBytes);

#endif // STORAGE_H