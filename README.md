# ESP32 mini ebook reader

The ebook reader uses ESP32's flash storage to store books and reading positions. The system combines LittleFS for book content storage and Preferences for metadata storage.

## Status

Project stopped because my waveshare eink screen takes too long to refresh.
I may continue if I found a faster refresh screen.

## Connection

 - use ground near P23
 - P25 : BUTTON_NEXT_PIN
 - P26 : BUTTON_PREV_PIN
 - P27 : BUTTON_MENU_PIN

## Storage System Design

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

## Flash Storage Configuration

### LittleFS Partition Size

**The Problem:** The default Arduino IDE partition scheme allocates only ~1.4MB for LittleFS, which is insufficient for your ebook files (your books total ~1.6MB).

**The Solution:** Use the built-in **"NO OTA / 1MB App / 3MB SPIFFS (littlefs)"** partition scheme, which provides 3MB for LittleFS (your 1.6MB books + ~1.4MB headroom).

### How to Configure in Arduino IDE

1. **Select your board:**
   - `Tools` > `Board` > `ESP32 Dev Module` (or your specific ESP32 board)

2. **Select the partition scheme:**
   - `Tools` > `Partition Scheme`
   - Select **"NO OTA / 1MB App / 3MB SPIFFS (littlefs)"**

3. **Upload the firmware:**
   - Click the upload button (right arrow icon)
   - Arduino IDE will flash the firmware with the correct partition layout

4. **Upload LittleFS data files:**
   - Install LittleFS upload plugin: https://github.com/earlephilhower/arduino-littlefs-upload
   - Go to `Tools` > `ESP32 LittleFS Data Upload`
   - Select your `data/` folder containing converted ebooks
   - Click Upload
   - if errors occurs, close serial monitor window

### Partition Layout (NO OTA / 1MB App / 3MB SPIFFS)

| Partition | Size | Purpose |
|-----------|------|---------|
| **Apps** | 1MB | Firmware code |
| **SPIFFS (LittleFS)** | 3MB | Your ebook files |
| **OTA** | - | Not available |

**Why this works:**
- 3MB SPIFFS partition > your 1.6MB books = ~1.4MB headroom
- Perfect for 1-3 ebooks at 300-800KB each
- Plenty of room to grow your library

### Summary

| Step | Action |
|------|--------|
| 1 | `Tools` > `Board` > `ESP32 Dev Module` |
| 2 | `Tools` > `Partition Scheme` > `NO OTA / 1MB App / 3MB SPIFFS (littlefs)` |
| 3 | Upload firmware |
| 4 | `Tools` > `ESP32 LittleFS Data Upload` |
| 5 | Select `data/` folder |
| 6 | Upload LittleFS files |

**This configuration is tested and works with your ESP32 e-Paper driver board.**

## Text Layout Engine

### Overview
The ebook reader now features a **true layout engine** that solves the "missing words" problem during page transitions by implementing proper word-by-word text layout and pagination.
