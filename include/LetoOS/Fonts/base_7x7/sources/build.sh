GENERATOR=${LETO_PATH}/LetoOS/utility/fontmap2c.py

python3 ${GENERATOR} base_7x7_ascii.bmp base_7x7_ascii
python3 ${GENERATOR} base_7x7_rus.bmp base_7x7_rus --skip-empty
python3 ${GENERATOR} base_7x7_ascii.bmp base_7x7_rus.bmp --to-ttf base_7x7.ttf
