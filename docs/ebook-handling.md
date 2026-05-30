# Ebook Handling and File Transfer

## Book File Format

### Content Format
- **Encoding**: Plain text with hex-escaped accented characters
- **Example**: `Caf\xE9` instead of `Café`
- **Line breaks**: Standard `\n` characters
- **Paragraphs**: Double line breaks (`\n\n`)

### File Structure
```
Book Title: My Book
Author: Author Name

Chapter 1

This is the first paragraph of chapter one.

This is the second paragraph.

Chapter 2
...
```

### Character Encoding Requirements
All non-ASCII characters must be hex-escaped:
- `é` → `\xE9`
- `è` → `\xE8`
- `ê` → `\xEA`
- `à` → `\xE0`
- `ç` → `\xE7`
- `ù` → `\xF9`
- `ü` → `\xFC`
- `ñ` → `\xF1`
- `¿` → `\xBF`
- `¡` → `\xA1`

## File Transfer Methods

### 1. Direct Filesystem Upload (Development) ✅

**Method**: Copy files directly to LittleFS partition using Arduino IDE

**Process**:
1. Create `/data/` directory in your sketch folder
2. Place text files with `.txt` extension directly in this directory
3. Install LittleFS upload plugin: https://github.com/earlephilhower/arduino-littlefs-upload
4. Use "Tools > ESP32 LittleFS Data Upload" in Arduino IDE
5. Alternatively use esptool:
   ```bash
   esptool --chip esp32 --port /dev/ttyUSB0 write_flash 0x290000 mklittlefs.bin
   ```
6. Files will be available in the root directory on the device

**Simplified Approach**: Books are now stored in root directory for easier access
**Verified Working**: Tested with mobydick.txt sample book using NO OTA / 1MB App / 3MB SPIFFS (littlefs) partition

**Pros**:
- Simple for development
- No additional hardware required
- Fast for initial testing

**Cons**:
- Requires USB connection
- Not user-friendly for end users
- Limited by flash size

### 2. Serial Upload Protocol

**Method**: Custom protocol over USB serial connection

**Protocol Specification**:

#### Upload Command Format:
```
UPLOAD <filename> <filesize> <checksum>
```

#### Response Format:
```
OK <checksum>  // Success
ERROR <message> // Failure
```

#### Data Transfer:
- File sent in 128-byte chunks
- Each chunk prefixed with sequence number
- CRC-16 checksum verification

**Example Session**:
```
// Host sends:
UPLOAD mybook.txt 1024 ABC123

// Device responds:
READY

// Host sends data chunks:
0: <128 bytes of data>
1: <128 bytes of data>
...

// Device responds:
OK ABC123
```

**Pros**:
- Works with existing hardware
- Can be automated with scripts
- Good for development and testing

**Cons**:
- Requires custom client software
- Slower than direct upload
- USB connection required

### 3. WiFi OTA Upload (Future)

**Method**: Web interface for wireless file upload

**Implementation Plan**:
1. Add WiFi support to firmware
2. Create web server with upload endpoint
3. HTML interface for book management
4. REST API for file operations

**Web Interface Features**:
- File upload form
- Book list with progress indicators
- Delete/rename functionality
- Storage usage display

**API Endpoints**:
- `POST /upload` - Upload new book
- `GET /books` - List available books
- `DELETE /books/:id` - Delete book
- `GET /storage` - Storage info

**Pros**:
- User-friendly
- Wireless operation
- Remote access possible
- Easy file management

**Cons**:
- More complex implementation
- Requires WiFi setup
- Higher power consumption
- Security considerations

### 4. SD Card Reader (Hardware Option)

**Method**: Add microSD card slot for physical file transfer

**Hardware Requirements**:
- MicroSD card module (~$2)
- Additional GPIO pins
- Physical access to device

**Software Integration**:
- SD library for file operations
- Automatic book scanning on boot
- Optional: Copy books from SD to flash

**Pros**:
- Large storage capacity
- Easy file management via computer
- No wireless setup needed
- Standard FAT32 format

**Cons**:
- Additional hardware cost
- Physical access required
- More complex enclosure
- Potential reliability issues

## Recommended Implementation Path

### Phase 1: Development Setup (Completed ✅)
1. **✅ Implemented direct filesystem upload** using LittleFS plugin
2. **✅ Created sample book files** (mobydick.txt in data/books/)
3. **✅ Tested storage functionality** - successfully reads uploaded books

### Phase 2: Serial Upload
1. **Add serial command parser** to main loop
2. **Implement upload protocol** in storage.h
3. **Create Python upload script** for easy use
4. **Test with various book sizes**

### Phase 3: WiFi Integration (Future)
1. **Add WiFi support** to firmware
2. **Create web server** with upload endpoint
3. **Implement security** (basic auth)
4. **Test wireless upload** functionality

## Book Management Functions

### Current Implementation
```cpp
// List available books
int listAvailableBooks(BookInfo* books, int maxBooks)

// Get book content
bool readBookContent(const char* bookFilename, char* buffer, size_t bufferSize, uint32_t* bytesRead)

// Save reading position
bool saveReadingPosition(const char* bookFilename, uint32_t position)

// Load reading position
bool loadReadingPosition(const char* bookFilename, uint32_t* position)
```

### Text Layout Engine (NEW)
```cpp
// Layout a single line with word wrapping
uint32_t layoutSingleLine(const char* content, uint32_t startPos, uint32_t maxWidth, TextLine* lineOut)

// Layout complete page with exact character tracking
PageLayout layoutPage(const char* content, uint32_t startPos, uint32_t contentLength, uint32_t maxWidth, uint32_t maxLines)

// Calculate page breaks using layout engine
uint32_t calculateVisualPageBreak(const char* content, uint32_t startPos, uint32_t totalLength)
```

### Future Enhancements
```cpp
// Delete book
bool deleteBook(const char* bookFilename)

// Get book metadata
bool getBookInfo(const char* bookFilename, BookMetadata* metadata)

// Search books
int searchBooks(const char* query, BookInfo* results, int maxResults)

// Import from SD card
int importBooksFromSD()
```

## File Format Conversion Tools

### EPUB to Text Converter (Future)
```javascript
// Node.js script to convert EPUB to our text format
const epub = require('epub');
const fs = require('fs');

function convertEpub(inputPath, outputPath) {
    // Extract text content
    // Clean HTML tags
    // Convert accents to hex escapes
    // Add metadata header
    // Save as plain text
}
```

### Accent Conversion Helper
```cpp
// Helper function to create hex-escaped strings
const char* createHexEscapedString(const char* input) {
    // Convert accented characters to \xNN format
    // Handle common French/Spanish accents
    // Preserve ASCII characters
}
```

## Error Handling and Recovery

### Storage Error Conditions
- Filesystem mount failure
- File read/write errors
- Checksum mismatches
- Storage full
- Corrupted files

### Recovery Strategies
1. **Automatic retry** for transient errors
2. **Fallback mode** with limited functionality
3. **Error logging** to serial console
4. **User notification** via display
5. **Factory reset** option for severe corruption

## Performance Considerations

### Storage Performance
- **LittleFS**: ~200KB/s read, ~100KB/s write
- **Preferences**: ~1ms access time
- **Buffer sizes**: Optimize for 512-byte sectors

### Memory Usage
- **Book buffer**: 4KB working buffer
- **Filename cache**: Store recent book names
- **Position cache**: Keep positions in memory

### Power Impact
- **Flash writes**: ~10mA during operation
- **Idle**: <1mA
- **Optimization**: Batch writes, minimize flash access

## Future Enhancements

### Advanced Features
- **Book compression** (LZW or gzip)
- **Encryption** for DRM-like protection
- **Metadata database** for faster searching
- **Cloud sync** integration
- **Automatic updates** for firmware

### User Experience
- **Progress tracking** across devices
- **Bookmarks** and annotations
- **Reading statistics**
- **Custom fonts** and themes
- **Text-to-speech** integration

## Implementation Checklist

### Storage System
- [x] Implement direct filesystem upload support (LittleFS plugin)
- [x] Create sample book files (mobydick.txt)
- [x] Test current storage functions (working)
- [ ] Add serial upload protocol
- [ ] Create Python upload script
- [ ] Design WiFi upload architecture
- [ ] Implement basic web interface
- [ ] Add security measures
- [ ] Test with various book sizes
- [ ] Optimize storage performance

### Text Layout Engine (COMPLETED)
- [x] **Implement word-by-word tokenization**
- [x] **Create line building algorithm** with exact width measurement
- [x] **Add paragraph detection** for double newlines
- [x] **Integrate with pagination system**
- [x] **Fix missing words issue** between page transitions
- [x] **Test with various content types** (short/long words, mixed punctuation)
- [x] **Optimize performance** for minimal memory usage

### Display Refresh Optimization (COMPLETED)
- [x] **Implement partial refresh mode** - header/footer only
- [x] **Add bulk refresh threshold** - automatic full refresh every N pages
- [x] **Add runtime control functions** - setRefreshMode, forceFullRefresh
- [x] **Add debug output** - serial monitoring for refresh mode
- [x] **Integrate with layout engine** - seamless pagination
- [x] **Test partial refresh** - verify 200-500ms performance
- [x] **Test bulk refresh** - verify artifact prevention
- [x] **Add documentation** - complete refresh system docs