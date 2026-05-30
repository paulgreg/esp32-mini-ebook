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
- [X] Create text rendering system
- [X] Implement word wrapping for display width
- [X] Add page navigation logic
- [X] handle line height spacing
- [X] display % of progression instead of page x/z
- [X] **Implement true layout engine** - word-by-word processing with exact character tracking
- [X] **Fix pagination issues** - eliminate missing words between pages
- [X] **Add paragraph handling** - preserve double newlines as paragraph breaks
- [X] **Implement display refresh optimization** - partial/full refresh strategy
- [X] **Add bulk refresh** - automatic full refresh every N pages
- [X] **Add runtime control** - setRefreshMode, forceFullRefresh functions

## Phase 3: Storage System
- [x] Design flash storage structure (LittleFS + Preferences)
- [x] Implement LittleFS initialization and filesystem operations
- [x] Create book position saving/loading using Preferences
- [x] Add basic error handling for storage operations
- [x] Test storage reliability with sample books (mobydick.txt)

## Phase 4: display book content

- [X] Display first page of the book instead of demo text
- [X] wait a few seconds, then display next page and loop again
- [X] update progression %

## Phase 5: EPUB Processing Script

- [X] Create nodejs script to extract raw text from EPUB
- [X] nodejs script should also accepts txt files
- [X] remove line break in sentence.
- [X] Implement basic text cleaning, for example, replace chars like "—" by ASCII char like "-"
- [X] encode french/spanish accents, for exemple, convert `é` to `\xE9`A


## Phase 6: Button Integration

- [ ] Select GPIO pins for buttons (suggest: GPIO 23, 22, 21)
- [ ] Implement button debouncing
- [ ] Add button event handling
- [ ] Test button functionality with display updates

## Phase 7: Book Selection Menu

- [ ] Design simple text-based menu
- [ ] Implement arrow navigation
- [ ] Add book selection logic
- [ ] Create book metadata structure (title+author string)
- [ ] Test menu navigation

## Phase 8: Fast refresh

- [ ] try fast refresh on partial updates (search for GxEPD2 and waveshare 2.7" screen)

## Phase 9: Power Optimization

- [ ] remove useless debug message to only usefull ones
- [ ] Disable serial communication in production mode (via #define DEBUG in parameters)
- [ ] Implement power-saving between button presses (possible ?)
- [ ] Implement sleep mode when idle (possible ?)
- [ ] see if we can optimize render, maybe by computing what can be done in conversion script ?

## Phase 10: Final Touches

- [ ] check for dead code or sample data
- [ ] Code review
- [ ] limit docs : only README.md and technical design in docs.
- [ ] Documentation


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
