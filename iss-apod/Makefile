# ISS tracker and APOD for the C64 Ultimate
#   make            -> iss-apod.prg (needs a current cc65 from git)
#   make disk       -> iss-apod.d64 (needs c1541 from VICE)
#   make C64U_DEBUG=1  adds a status line after each request

PROGRAM := iss-apod
SRC := $(wildcard src/c64/*.c src/c64/*.s)
CFLAGS := -t c64 -Os --static-locals -DC64U
ifdef C64U_DEBUG
CFLAGS += -DC64U_DEBUG
endif

CL65 := $(if $(CC65_HOME),$(CC65_HOME)/bin/cl65,cl65)

all: $(PROGRAM).prg

$(PROGRAM).prg: $(SRC) $(wildcard src/c64/*.h)
	$(CL65) $(CFLAGS) -m $(PROGRAM).map -o $@ $(SRC)

disk: $(PROGRAM).prg
	rm -f $(PROGRAM).d64
	c1541 -format "iss apod,u1" d64 $(PROGRAM).d64 -write $(PROGRAM).prg "iss apod"

clean:
	rm -f $(PROGRAM).prg $(PROGRAM).map $(PROGRAM).d64 src/c64/*.o

.PHONY: all disk clean
