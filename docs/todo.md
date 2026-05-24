# ESP32 Mini Ebook Reader - Development Plan

## Overview
Build a simple ebook reader using ESP32 with Waveshare 2.7" 3-color e-ink display, focusing on minimal functionality and iterative development.

## Hardware Setup
- ESP32 with Waveshare 2.7" 3-color e-ink display
- 2-3 physical buttons (next, previous, ok) to be connected to GPIO pins
- Adafruit power board with battery and power switch
- Internal flash for storage

## Phase 1: Basic Display Setup (Completed)
- [x] Initialize display with existing GxEPD2 library
- [x] Basic display test working
- [x] Create simple text display function
- [x] Test different font sizes
- [x] Implement basic page structure with header, content, footer
- [x] Simplify text display using character limiting instead of complex wrapping
- [x] Optimize layout and spacing
- [x] Extract header and footer functions for cleaner code
- [x] Implement dynamic line height calculation based on font metrics
- [x] Fix compilation errors in display.h

## Current Font Configuration
- **FONT_READING_9PT**: Roboto_Regular9pt8b - Primary reading font (smaller)
- **FONT_READING_10PT**: Roboto_Regular10pt8b - Primary reading font (larger)
- **FONT_UI**: Roboto_Bold10pt8b - UI elements and headers

## Accent Character Handling
- [x] Implemented hex-escaping for accented characters (\xNN format)
- [x] Added helper function `createHexEscapedString()` for testing
- [x] Updated test strings with proper hex-escaped accents
- [x] Matches server-side conversion format

## Character Encoding Format
Accented characters must be encoded as hex escapes:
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

## Phase 2: Text Display and Pagination
- [ ] Create text rendering system
- [ ] Implement word wrapping for display width
- [ ] Add page navigation logic
- [ ] handle line height spacing
- [ ] display % of progression instead of page x/z
- [ ] Test with sample text content
- [ ] Optimize text display performance

## Phase 3: Storage System
- [ ] Design flash storage structure
- [ ] Implement book position saving/loading (remember last book and last read character position)
- [ ] Add error handling for storage operations
- [ ] Test storage reliability
- [ ] Optimize storage usage

## Phase 4: EPUB Processing Script
- [ ] Create nodejs script to extract raw text from EPUB
- [ ] Implement basic text cleaning
- [ ] encode french/spanish accents
- [ ] Add pagination markers
- [ ] Test with sample EPUB files
- [ ] Create conversion pipeline


## Phase 5: Button Integration
- [ ] Select GPIO pins for buttons (suggest: GPIO 23, 22, 21)
- [ ] Implement button debouncing
- [ ] Add button event handling
- [ ] Test button functionality with display updates
- [ ] Implement power-saving between button presses

## Phase 6: Book Selection Menu
- [ ] Design simple text-based menu
- [ ] Implement arrow navigation
- [ ] Add book selection logic
- [ ] Create book metadata structure (title+author string)
- [ ] Test menu navigation

## Phase 8: Integration
- [ ] Combine all components
- [ ] Implement complete reading flow
- [ ] Add error handling throughout
- [ ] Test full system
- [ ] Optimize power consumption

## Phase 8: Final Touches
- [ ] Add basic battery monitoring
- [ ] Implement sleep mode when idle
- [ ] Add visual feedback for button presses
- [ ] Final testing and bug fixing
- [ ] Documentation

## Phase 9: Power Optimization
- [ ] Disable serial communication in production mode
- [ ] Optimize CPU frequency for e-ink display
- [ ] Implement aggressive power saving between page turns
- [ ] Test power consumption with different configurations
- [ ] Add production vs development mode toggle

## Technical Notes

### Display Specifications
- Resolution: 264x176 pixels
- Colors: Black, White, Red
- Current library: GxEPD2_3C

### Memory Constraints
- Limit ROM usage for libraries
- Optimize text storage format
- Consider compression for book content

### Power Management
- Minimize consumption during reading
- Quick wake-up from button press
- No deep sleep required (handled by power switch)

### Development Approach
- Iterative development with testing at each phase
- Keep code modular for easy maintenance
- Prioritize simplicity over features
- Focus on reliability and user experience
