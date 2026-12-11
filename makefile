TTY = /dev/ttyACM0
BUILD ?= debug
UF2_FILE = cmake-build-${BUILD}/src/drunk_vacuum.uf2

.PHONY: flash watch

flash:
	picotool load ${UF2_FILE} -f

watch:
	picocom -b 115200 ${TTY}