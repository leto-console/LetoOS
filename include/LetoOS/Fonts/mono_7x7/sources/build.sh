GENERATOR=${LETO_PATH}/LetoOS/utility/fontmap2c.py

python3 ${GENERATOR} mono_7x7_ascii.bmp mono_7x7_ascii
python3 ${GENERATOR} mono_7x7_rus.bmp mono_7x7_rus --skip-empty
python3 ${GENERATOR} mono_7x7_ascii.bmp mono_7x7_rus.bmp --to-ttf mono_7x7.ttf
