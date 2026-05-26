// Storage system for ESP32 mini ebook reader
// Uses LittleFS for book content and Preferences for metadata

#include <LittleFS.h>
#include <Preferences.h>
#include <cstring> // For strlen, strcmp, strncmp
#include <algorithm> // For min function

// Storage configuration
// Books are stored in root directory
#define MAX_BOOKS 10
#define MAX_FILENAME_LENGTH 31
#define MAX_BOOK_TITLE_LENGTH 31

// Storage system state
bool storageInitialized = false;
Preferences preferences;

// Book metadata structure
struct BookInfo {
    char filename[MAX_FILENAME_LENGTH];
    char title[MAX_BOOK_TITLE_LENGTH];
    uint32_t position;  // Last read character position
};

// Initialize storage system
bool initStorage() {
    if (storageInitialized) {
        return true;
    }

    // Initialize LittleFS
    if (!LittleFS.begin(true)) {  // true = format if mount fails
        Serial.println("Failed to mount LittleFS");
        return false;
    }

    // Initialize Preferences
    preferences.begin("ebook", false);  // false = read/write mode

    // Books are stored in root directory - no special directory needed

    storageInitialized = true;
    Serial.println("Storage system initialized");
    return true;
}

// Save reading position for a book
bool saveReadingPosition(const char* bookFilename, uint32_t position) {
    if (!storageInitialized && !initStorage()) {
        return false;
    }

    // Create a unique key for this book's position
    char key[64];
    snprintf(key, sizeof(key), "book_%s", bookFilename);

    // Save position to Preferences
    if (!preferences.putULong(key, position)) {
        Serial.println("Failed to save reading position");
        return false;
    }

    // Also save this as the last book read
    preferences.putString("last_book", bookFilename);

    return true;
}

// Load reading position for a book
bool loadReadingPosition(const char* bookFilename, uint32_t* position) {
    if (!storageInitialized && !initStorage()) {
        return false;
    }

    char key[64];
    snprintf(key, sizeof(key), "book_%s", bookFilename);

    // Try to load position from Preferences
    *position = preferences.getULong(key, 0);  // Default to 0 if not found
    return true;
}

// Get the last read book
bool getLastReadBook(char* filename, size_t bufferSize) {
    if (!storageInitialized && !initStorage()) {
        return false;
    }

    String lastBook = preferences.getString("last_book", "");
    if (lastBook.isEmpty()) {
        return false;
    }

    strncpy(filename, lastBook.c_str(), bufferSize - 1);
    filename[bufferSize - 1] = '\0';
    return true;
}

// List available books (looks for .txt files in root directory)
int listAvailableBooks(BookInfo* books, int maxBooks) {
    if (!storageInitialized && !initStorage()) {
        return 0;
    }

    int count = 0;
    
    // Debug: List all files to see what's available
    Serial.println("DEBUG: Scanning filesystem for .txt files:");
    
    // Open root directory and look for .txt files
    File root = LittleFS.open("/");
    if (!root || !root.isDirectory()) {
        Serial.println("Failed to open root directory");
        return 0;
    }

    File file = root.openNextFile();
    while (file && count < maxBooks) {
        if (!file.isDirectory()) {
            const char* filename = file.name();
            
            // Check if filename ends with .txt
            size_t len = strlen(filename);
            bool isTxtFile = (len > 4 && strcmp(filename + len - 4, ".txt") == 0);
            
            Serial.print("  Found: ");
            Serial.print(filename);
            Serial.print(" (txt: ");
            Serial.print(isTxtFile ? "yes" : "no");
            Serial.print(", size: ");
            Serial.print(file.size());
            Serial.println(")");
            
            if (isTxtFile) {
                // Store filename with leading / for proper path format
                char fullPath[64];
                snprintf(fullPath, sizeof(fullPath), "/%s", filename);
                
                strncpy(books[count].filename, fullPath, MAX_FILENAME_LENGTH - 1);
                strncpy(books[count].title, filename, MAX_BOOK_TITLE_LENGTH - 1);
                books[count].filename[MAX_FILENAME_LENGTH - 1] = '\0';
                books[count].title[MAX_BOOK_TITLE_LENGTH - 1] = '\0';

                Serial.print("  Adding book: ");
                Serial.print(books[count].filename);
                Serial.print(" (title: ");
                Serial.print(books[count].title);
                Serial.println(")");

                // Load saved reading position for this book
                loadReadingPosition(books[count].filename, &books[count].position);
                count++;
            }
        }
        file = root.openNextFile();
    }
    
    // CRITICAL: Close the root directory handle
    root.close();
    Serial.println("DEBUG: Closed root directory handle");

    Serial.print("DEBUG: Found ");
    Serial.print(count);
    Serial.println(" .txt books");
    
    return count;
}

// Read book content (simple direct file reading)
bool readBookContent(const char* bookFilename, char* buffer, size_t bufferSize, uint32_t* bytesRead) {
    if (!storageInitialized && !initStorage()) {
        return false;
    }

    Serial.print("DEBUG: Attempting to open: ");
    Serial.println(bookFilename);
    
    // Check if file exists first
    if (!LittleFS.exists(bookFilename)) {
        Serial.print("DEBUG: File does not exist: ");
        Serial.println(bookFilename);
        return false;
    }

    File file = LittleFS.open(bookFilename, "r");
    if (!file) {
        Serial.print("DEBUG: Failed to open book: ");
        Serial.println(bookFilename);
        return false;
    }

    Serial.print("DEBUG: Successfully opened file, reading content...");
    *bytesRead = file.readBytes(buffer, bufferSize - 1);
    buffer[*bytesRead] = '\0';
    file.close();
    
    Serial.print("DEBUG: Read ");
    Serial.print(*bytesRead);
    Serial.println(" bytes");
    
    return true;
}

// Check if storage is available
bool isStorageAvailable() {
    return storageInitialized;
}

// Get total and used storage space
void getStorageInfo(size_t* totalBytes, size_t* usedBytes) {
    *totalBytes = LittleFS.totalBytes();
    *usedBytes = LittleFS.usedBytes();
}