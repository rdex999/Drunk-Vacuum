TTY = /dev/ttyACM0
BUILD ?= debug
DRUNK_VACUUM_UF2 = cmake-build-${BUILD}/src/drunk_vacuum.uf2
SERVO_CONTROL_UF2 = cmake-build-${BUILD}/control/servo/servo_control.uf2
PICOCOM_FLAGS = --echo --omap crlf -b 115200

.PHONY: flash watch servo_control

flash:
	picotool load ${DRUNK_VACUUM_UF2} -f

watch:
	picocom ${PICOCOM_FLAGS} ${TTY}

servo_control:
	picotool load ${SERVO_CONTROL_UF2} -f
	@echo "Waiting for ${TTY}..."
	@while [ ! -e ${TTY} ]; do sleep 0.2; done
	picocom ${PICOCOM_FLAGS} ${TTY}
