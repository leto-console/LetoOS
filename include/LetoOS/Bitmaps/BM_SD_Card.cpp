// Format: page-major (SSD1306-native), LSB = top pixel in page
#include <stdint.h>
// Bitmap 18×18 px (3 pages, 54 bytes)
static const uint8_t __static_BM_SD_Default__[] = {
  0b00000000, 0b00000000, 0b00000000,  // col 0 (top bits = rows 0..7, etc.)
  0b00000000, 0b00000000, 0b00000000,  // col 1
  0b00000000, 0b00000000, 0b00000000,  // col 2
  0b00000000, 0b00000000, 0b00000000,  // col 3
  0b11110000, 0b01111111, 0b00000000,  // col 4
  0b11001000, 0b01111111, 0b00000000,  // col 5
  0b11111100, 0b01111111, 0b00000000,  // col 6
  0b11100100, 0b00111111, 0b00000000,  // col 7
  0b11111100, 0b00111111, 0b00000000,  // col 8
  0b11100100, 0b00111111, 0b00000000,  // col 9
  0b11111100, 0b00111111, 0b00000000,  // col 10
  0b11100100, 0b00111111, 0b00000000,  // col 11
  0b11111100, 0b01111111, 0b00000000,  // col 12
  0b11100100, 0b01111111, 0b00000000,  // col 13
  0b11111100, 0b01111111, 0b00000000,  // col 14
  0b00000000, 0b00000000, 0b00000000,  // col 15
  0b00000000, 0b00000000, 0b00000000,  // col 16
  0b00000000, 0b00000000, 0b00000000  // col 17
};
#include <Graphics/BitmapData.hpp>
BitmapData BM_SD_Default { 18, 18, __static_BM_SD_Default__ };
// Format: page-major (SSD1306-native), LSB = top pixel in page
#include <stdint.h>
// Bitmap 18×18 px (3 pages, 54 bytes)
static const uint8_t __static_BM_SD_Problems__[] = {
  0b00000000, 0b00000000, 0b00000000,  // col 0 (top bits = rows 0..7, etc.)
  0b00000000, 0b00000000, 0b00000000,  // col 1
  0b00000000, 0b00000000, 0b00000000,  // col 2
  0b00000000, 0b00000000, 0b00000000,  // col 3
  0b11110000, 0b01111111, 0b00000000,  // col 4
  0b11001000, 0b01111111, 0b00000000,  // col 5
  0b11111100, 0b01111111, 0b00000000,  // col 6
  0b01100100, 0b00111111, 0b00000000,  // col 7
  0b10111100, 0b00111111, 0b00000000,  // col 8
  0b10100100, 0b00101011, 0b00000000,  // col 9
  0b10111100, 0b00111101, 0b00000000,  // col 10
  0b01100100, 0b00111110, 0b00000000,  // col 11
  0b11111100, 0b01111111, 0b00000000,  // col 12
  0b11100100, 0b01111111, 0b00000000,  // col 13
  0b11111100, 0b01111111, 0b00000000,  // col 14
  0b00000000, 0b00000000, 0b00000000,  // col 15
  0b00000000, 0b00000000, 0b00000000,  // col 16
  0b00000000, 0b00000000, 0b00000000  // col 17
};
#include <Graphics/BitmapData.hpp>
BitmapData BM_SD_Problems { 18, 18, __static_BM_SD_Problems__ };
// Format: page-major (SSD1306-native), LSB = top pixel in page
#include <stdint.h>
// Bitmap 18×18 px (3 pages, 54 bytes)
static const uint8_t __static_BM_SD_NotConnected__[] = {
  0b00000000, 0b00000000, 0b00000000,  // col 0 (top bits = rows 0..7, etc.)
  0b00000000, 0b00000000, 0b00000000,  // col 1
  0b00000000, 0b00000000, 0b00000000,  // col 2
  0b00000000, 0b00000000, 0b00000000,  // col 3
  0b01110000, 0b01110111, 0b00000000,  // col 4
  0b01001000, 0b01110111, 0b00000000,  // col 5
  0b11111100, 0b01111010, 0b00000000,  // col 6
  0b11100100, 0b00111010, 0b00000000,  // col 7
  0b11111100, 0b00111101, 0b00000000,  // col 8
  0b11100100, 0b00111101, 0b00000000,  // col 9
  0b11111100, 0b00111101, 0b00000000,  // col 10
  0b11100100, 0b00111010, 0b00000000,  // col 11
  0b11111100, 0b01111010, 0b00000000,  // col 12
  0b01100100, 0b01110111, 0b00000000,  // col 13
  0b01111100, 0b01110111, 0b00000000,  // col 14
  0b00000000, 0b00000000, 0b00000000,  // col 15
  0b00000000, 0b00000000, 0b00000000,  // col 16
  0b00000000, 0b00000000, 0b00000000  // col 17
};
#include <Graphics/BitmapData.hpp>
BitmapData BM_SD_NotConnected { 18, 18, __static_BM_SD_NotConnected__ };
