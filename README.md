# ESP32 mini ebook reader

## Storage System Design

### Overview
The ebook reader uses ESP32's flash storage to store books and reading positions. The system combines LittleFS for book content storage and Preferences for metadata storage.

### Storage Components

#### 1. LittleFS File System
- **Purpose**: Store book content files
- **Location**: `/books/` directory
- **Format**: Plain text files with hex-escaped accented characters
- **Advantages**: 
  - Better performance than SPIFFS
  - More reliable with power loss
  - Supports larger files
  - Well-supported in Arduino-ESP32 core

#### 2. Preferences (NVS-based)
- **Purpose**: Store reading positions and metadata
- **Key structure**:
  - `last_book`: Name of the last read book
  - `book_<bookname>`: Last character position for each book
- **Advantages**:
  - Fast key-value storage
  - Wear-leveling built-in
  - Persistent across reboots
  - Simple API

### File Structure
```
/
├── book1.txt
├── book2.txt
└── ...
```

**Simplified**: Books are stored directly in the root directory for easier management.

### Data Flow

1. **Book Selection**: User selects book from menu
2. **Position Load**: System loads last position from Preferences
3. **Content Read**: Book content read from LittleFS
4. **Position Save**: Current position saved to Preferences on page change

### Future HTTP Integration
The storage system is designed with future HTTP integration in mind:
- Simple file naming conventions for easy HTTP access
- Metadata structure that can be extended for remote management
- Reserved namespace for HTTP-related functionality

### Error Handling
- Filesystem initialization checks
- Read/write error detection
- Fallback mechanisms for corrupted data
- Graceful degradation when storage is full