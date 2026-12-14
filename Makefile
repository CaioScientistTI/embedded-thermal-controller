CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Werror -O2
LDLIBS  = -lm

all: thermal_sim

thermal_sim: src/main.c src/thermal_controller.c src/thermal_controller.h
	$(CC) $(CFLAGS) src/main.c src/thermal_controller.c -o $@ $(LDLIBS)

test_thermal: tests/test_thermal.c src/thermal_controller.c src/thermal_controller.h
	$(CC) $(CFLAGS) tests/test_thermal.c src/thermal_controller.c -o $@ $(LDLIBS)

test: test_thermal
	./test_thermal

clean:
	rm -f thermal_sim test_thermal

.PHONY: all test clean
