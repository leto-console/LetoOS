// Format: page-major (SSD1306-native), LSB = top pixel in page
#include <stdint.h>
// Bitmap 18×18 px (3 pages, 54 bytes)
static const uint8_t __static_BM_Radio_Default__[] = {
  0b00000000, 0b00000000, 0b00000000,  // col 0 (top bits = rows 0..7, etc.)
  0b00000000, 0b00000000, 0b00000000,  // col 1
  0b00000000, 0b00000000, 0b00000000,  // col 2
  0b10000000, 0b00000000, 0b00000000,  // col 3
  0b01000000, 0b00000100, 0b00000000,  // col 4
  0b01000000, 0b00000010, 0b00000000,  // col 5
  0b00100000, 0b00000010, 0b00000000,  // col 6
  0b00100000, 0b00010001, 0b00000000,  // col 7
  0b00100000, 0b00011001, 0b00000000,  // col 8
  0b00100000, 0b00011001, 0b00000000,  // col 9
  0b00100000, 0b00010001, 0b00000000,  // col 10
  0b00100000, 0b00000010, 0b00000000,  // col 11
  0b01000000, 0b00000010, 0b00000000,  // col 12
  0b01000000, 0b00000100, 0b00000000,  // col 13
  0b10000000, 0b00000000, 0b00000000,  // col 14
  0b00000000, 0b00000000, 0b00000000,  // col 15
  0b00000000, 0b00000000, 0b00000000,  // col 16
  0b00000000, 0b00000000, 0b00000000  // col 17
};
#include <Graphics/BitmapData.hpp>
BitmapData BM_Radio_Default { 18, 18, __static_BM_Radio_Default__ };
// Format: page-major (SSD1306-native), LSB = top pixel in page
#include <stdint.h>
// Bitmap 18×18 px (3 pages, 54 bytes)
static const uint8_t __static_BM_Radio_Problems__[] = {
  0b00000000, 0b00000000, 0b00000000,  // col 0 (top bits = rows 0..7, etc.)
  0b00000000, 0b00000000, 0b00000000,  // col 1
  0b00000000, 0b00000000, 0b00000000,  // col 2
  0b10000000, 0b00000000, 0b00000000,  // col 3
  0b01000000, 0b00000100, 0b00000000,  // col 4
  0b01000000, 0b00000010, 0b00000000,  // col 5
  0b01011000, 0b00000010, 0b00000000,  // col 6
  0b00011100, 0b00010000, 0b00000000,  // col 7
  0b11001100, 0b00010110, 0b00000000,  // col 8
  0b11101100, 0b00010110, 0b00000000,  // col 9
  0b00111100, 0b00010000, 0b00000000,  // col 10
  0b01011000, 0b00000010, 0b00000000,  // col 11
  0b01000000, 0b00000010, 0b00000000,  // col 12
  0b01000000, 0b00000100, 0b00000000,  // col 13
  0b10000000, 0b00000000, 0b00000000,  // col 14
  0b00000000, 0b00000000, 0b00000000,  // col 15
  0b00000000, 0b00000000, 0b00000000,  // col 16
  0b00000000, 0b00000000, 0b00000000  // col 17
};
#include <Graphics/BitmapData.hpp>
BitmapData BM_Radio_Problems { 18, 18, __static_BM_Radio_Problems__ };
// Format: page-major (SSD1306-native), LSB = top pixel in page
#include <stdint.h>
// Bitmap 18×18 px (3 pages, 54 bytes)
static const uint8_t __static_BM_Radio_NotConnected__[] = {
  0b00000000, 0b00000000, 0b00000000,  // col 0 (top bits = rows 0..7, etc.)
  0b00000000, 0b00000000, 0b00000000,  // col 1
  0b00000000, 0b00000000, 0b00000000,  // col 2
  0b00000000, 0b00000000, 0b00000000,  // col 3
  0b00100000, 0b00000010, 0b00000000,  // col 4
  0b00100000, 0b00000010, 0b00000000,  // col 5
  0b01000000, 0b00000001, 0b00000000,  // col 6
  0b01000000, 0b00010001, 0b00000000,  // col 7
  0b10000000, 0b00011000, 0b00000000,  // col 8
  0b10000000, 0b00011000, 0b00000000,  // col 9
  0b01000000, 0b00010001, 0b00000000,  // col 10
  0b01000000, 0b00000001, 0b00000000,  // col 11
  0b00100000, 0b00000010, 0b00000000,  // col 12
  0b00100000, 0b00000010, 0b00000000,  // col 13
  0b00000000, 0b00000000, 0b00000000,  // col 14
  0b00000000, 0b00000000, 0b00000000,  // col 15
  0b00000000, 0b00000000, 0b00000000,  // col 16
  0b00000000, 0b00000000, 0b00000000  // col 17
};
#include <Graphics/BitmapData.hpp>
BitmapData BM_Radio_NotConnected { 18, 18, __static_BM_Radio_NotConnected__ };
