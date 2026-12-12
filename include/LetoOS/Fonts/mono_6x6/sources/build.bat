set GENERATOR=%LETO_PATH%/LetoCore/Utils/fontmap2c.py

python3 %GENERATOR% mono_6x6_ascii.bmp mono_6x6_ascii
python3 %GENERATOR% mono_6x6_rus.bmp mono_6x6_rus --skip-empty
python3 %GENERATOR% mono_6x6_ascii.bmp mono_6x6_rus.bmp --to-ttf mono_6x6.ttf
