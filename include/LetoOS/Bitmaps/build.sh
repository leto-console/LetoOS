#!/bin/sh

generator_path="./../../../utility/main.py"

python3 "$generator_path" \
  BM_Ava0.png \
  BM_Ava1.png \
  BM_Ava2.png \
  BM_Crown.png \
  BM_Emoji_1F47D.png \
  BM_Emoji_1F60E.png \
  BM_Emoji_1F914.png \
  BM_Emoji_1F920.png \
  BM_Create.png \
  BM_Bound.png \
  Bitmaps --struct --invert

python3 "$generator_path" \
  BM_SD_Default.png \
  BM_SD_Problems.png \
  BM_SD_NotConnected.png \
  BM_SD_Card --struct --invert

python3 "$generator_path" \
  BM_Radio_Default.png \
  BM_Radio_Problems.png \
  BM_Radio_NotConnected.png \
  BM_Radio --struct --invert

python3 "$generator_path" \
  BM_Eye1.png \
  BM_Eye2.png \
  BM_Eye3.png \
  BM_Eye4.png \
  BM_Eye5.png \
  BM_Eyes --struct
