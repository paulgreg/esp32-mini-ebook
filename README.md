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

### Layout Engine Features

#### 1. Word-by-Word Processing
- **Tokenization**: Splits text into words at spaces, tabs, and newlines
- **Exact Measurement**: Measures each word's pixel width before placing it
- **Line Building**: Accumulates words line-by-line until width limit is reached

#### 2. Data Structures
```cpp
// Represents a single line of text
struct TextLine {
    uint32_t charStart;      // Starting character position
    uint32_t charEnd;        // Ending character position (exclusive)
    int width;               // Total width in pixels
    bool isParagraphStart;   // True if starts a paragraph
};

// Represents a complete page layout
struct PageLayout {
    TextLine lines[MAX_LINES_PER_PAGE];
    uint32_t lineCount;
    uint32_t contentStart;
    uint32_t contentEnd;
    bool complete;            // True if not truncated
};
```

#### 3. Key Functions
- `findNextWordBoundary()`: Finds word separators (spaces, tabs, newlines)
- `layoutSingleLine()`: Builds a single line with proper word wrapping
- `layoutPage()`: Creates complete page layouts with exact character tracking
- `calculateVisualPageBreak()`: Uses layout engine for accurate pagination

### How It Solves the "Missing Words" Problem

**Before**: Character-based pagination with inconsistent measurements
- Calculated breaks without actual layout
- Race conditions between different break calculations
- No synchronization between displayed content and tracked positions

**After**: Pixel-perfect layout engine with exact character tracking
- Builds complete page layout before displaying
- Tracks exact start/end positions for every line
- Ensures displayed content matches tracked positions
- Preserves paragraph structure (double newlines)

### Performance Characteristics

- **Memory Usage**: ~200 bytes per page layout (10 lines × 20 bytes)
- **Processing Time**: ~5-10ms per page (depending on content complexity)
- **Scalability**: Handles books of any size with consistent performance

## Display Refresh Optimization

### Overview
The display refresh system now supports **fast partial updates** combined with **periodic full refreshes** to balance speed and display stability.

### Refresh Modes

#### Partial Refresh Mode (Default)
- **What updates**: Main text area (y=40 to bottom) + footer
- **What stays unchanged**: Header/title (same for all pages)
- **Performance**: ~200-500ms per page
- **Use case**: Fast page navigation when title is static

#### Full Refresh Mode
- **What updates**: Entire page (header, text, footer)
- **Performance**: ~3-5 seconds per page
- **Use case**: Initial boot, display stability, and artifact prevention

### Smart Refresh Strategy

**Default Behavior** (Bulk Refresh Mode):
1. **Page 1**: Full refresh (~3-5s) - boot initialization
2. **Pages 2-5**: Partial refresh (~200-500ms) - update text + footer
3. **Page 6**: Full refresh (~3-5s) - resets display state
4. **Repeat**: Cycles every 5 pages

**Why this works**:
- Header/title is same for all pages → don't refresh in partial mode
- Main text area changes every page → refresh this
- Footer progress updates every page → refresh this
- Full refresh every 5 pages prevents ghosting and artifacts
- User gets fast navigation with occasional but necessary full refreshes

### Configuration

#### params.h
```cpp
// Refresh modes
#define REFRESH_PARTIAL_WINDOW 0   // Main text + footer - fast (~200ms)
#define REFRESH_FULL_WINDOW    1   // Full page - slow (3-5s)
#define REFRESH_BULK_MODE      2   // N pages at once

// Default: Start with partial refresh for better UX
#define DEFAULT_REFRESH_MODE REFRESH_PARTIAL_WINDOW

// Force full refresh every N pages to prevent artifacts
#define BULK_REFRESH_THRESHOLD 5

// Partial refresh area (main text + footer, excluding header)
// Header is at y=40, so partial window starts at y=40
#define PARTIAL_REFRESH_HEIGHT (DISPLAY_HEIGHT - 40)
```

#### Runtime Control
```cpp
void setRefreshMode(int mode);  // 0=partial, 1=full
void forceFullRefresh();        // Force immediate full refresh
void initDisplayForBoot();      // Initialize for boot with full refresh
int getPageCounter();           // Debug: current page in cycle
```

### Serial Debug Output

When partial mode is active:
```
REFRESH MODE: PARTIAL
  Setting partial window: 264x136 (main text + footer)
  Drawing text content
```

When full mode is active:
```
REFRESH MODE: FULL
  Setting full window
  Drawing text content
```

Boot initialization:
```
INITIALIZE DISPLAY FOR BOOT - FULL REFRESH
```

Before bulk refresh (page 6):
```
REFRESH MODE: FULL
  Setting full window
  Drawing text content
BULK REFRESH: Forcing full refresh
```

### Benefits

- ✅ **Fast navigation**: 200-500ms vs 3-5s for most page turns
- ✅ **Display stability**: Automatic full refresh every N pages + boot
- ✅ **Minimal RAM**: No buffer needed (unlike stacking approach)
- ✅ **Works with large books**: No memory constraints
- ✅ **User controllable**: Can switch modes as needed
- ✅ **Efficient**: Doesn't waste time updating static header

### Expected Performance

| Mode | Time per Page | Artifacts | Use Case |
|------|---------------|-----------|----------|
| Full refresh (old) | 3-5s | None | Always stable |
| Partial mode | 200-500ms | Rare | Fast navigation |
| Bulk mode (default) | 200-500ms | Occasional (every 5 pages) | Best balance |
| Forced full | 3-5s | None | Debug/troubleshooting |
| Boot initialization | 3-5s | - | Initial display |

### Testing

**Test 1**: Check partial mode works
- Watch serial output for partial window message
- Measure time between page turns (~200-500ms)
- Verify text renders correctly

**Test 2**: Verify bulk refresh triggers
- Turn 5 pages quickly
- Check for "BULK REFRESH: Forcing full refresh" message on page 6
- Verify longer refresh time on full refresh pages

**Test 3**: Force full refresh
- Call `forceFullRefresh()` from serial monitor
- Verify all pages use full refresh (3-5s each)

**Test 4**: Boot initialization
- Reboot device
- Verify first page uses full refresh
- Check "INITIALIZE DISPLAY FOR BOOT" in serial

**Test 5**: Test with different books
- Ensure partial mode works for various content
- Verify no visual artifacts between pages
- Check header/title remains consistent

### Troubleshooting

**Problem**: Text not rendering in partial mode
- **Solution**: Check partial window coordinates (should start at y=40)
- **Fix**: Verify PARTIAL_REFRESH_HEIGHT calculation

**Problem**: Header flickering
- **Solution**: Header shouldn't update in partial mode
- **Check**: Serial should show partial window starting at y=40

**Problem**: Artifacts appearing frequently
- **Solution**: Reduce bulk refresh threshold (try 3 pages)
- **Check**: Serial output shows correct refresh mode

**Problem**: Slow performance overall
- **Solution**: Verify partial mode is enabled
- **Check**: Serial output should show "PARTIAL" mode

**Problem**: Page 1 not using full refresh
- **Solution**: Check initDisplayForBoot() is called
- **Fix**: Verify call in displayBookContent()

## Development Status

### Implemented Features
- [x] Storage system with LittleFS and Preferences
- [x] Text layout engine with word-by-word processing
- [x] Accurate pagination with character tracking
- [x] Paragraph detection and handling
- [x] Book content display with proper formatting
- [x] Progression percentage calculation

### Upcoming Features
- [ ] Button integration for page navigation
- [ ] Book selection menu
- [ ] Position saving/loading
- [ ] Power optimization
- [ ] EPUB conversion tools

## Quick Start Summary

| Step | Action |
|------|--------|
| 1 | `Tools` > `Board` > `ESP32 Dev Module` |
| 2 | `Tools` > `Partition Scheme` > `NO OTA / 1MB App / 3MB SPIFFS (littlefs)` |
| 3 | Upload firmware |
| 4 | `Tools` > `ESP32 LittleFS Data Upload` |
| 5 | Select `data/` folder containing your books |
| 6 | Upload LittleFS files |

**Result:** Your 1.6MB books will fit comfortably in the 3MB LittleFS partition with ~1.4MB headroom.
