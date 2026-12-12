set GENERATOR=%LETO_PATH%/LetoCore/Utils/fontmap2c.py

python3 %GENERATOR% base_6x6_ascii.bmp base_6x6_ascii
python3 %GENERATOR% base_6x6_rus.bmp base_6x6_rus --skip-empty
python3 %GENERATOR% base_6x6_ascii.bmp base_6x6_rus.bmp --to-ttf base_6x6.ttf
