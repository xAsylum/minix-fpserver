INC=-Iinc
CFLAGS=$(INC)
TBIN=tbin
TSRC=tsrc
FX= mass_kill.x simple.x some_kills.x two_stores.x wait_exit.x wait_storage.x mass_waits.x wait_signal.x
FFX= ${FX:S/^/$(TBIN)\//}

all: $(FFX)

$(TBIN)/mass_kill.x: $(TSRC)/mass_kill.c
	cc $(CFLAGS) $(.ALLSRC) -o $(.TARGET)

$(TBIN)/simple.x: $(TSRC)/simple.c
	cc $(CFLAGS) $(.ALLSRC) -o $(.TARGET)

$(TBIN)/some_kills.x: $(TSRC)/some_kills.c
	cc $(CFLAGS) $(.ALLSRC) -o $(.TARGET)

$(TBIN)/two_stores.x: $(TSRC)/two_stores.c
	cc $(CFLAGS) $(.ALLSRC) -o $(.TARGET)

$(TBIN)/wait_exit.x: $(TSRC)/wait_exit.c
	cc $(CFLAGS) $(.ALLSRC) -o $(.TARGET)

$(TBIN)/wait_storage.x: $(TSRC)/wait_storage.c
	cc $(CFLAGS) $(.ALLSRC) -o $(.TARGET)

$(TBIN)/mass_waits.x: $(TSRC)/mass_waits.c
	cc $(CFLAGS) $(.ALLSRC) -o $(.TARGET)

$(TBIN)/wait_signal.x: $(TSRC)/wait_signal.c
	cc $(CFLAGS) $(.ALLSRC) -o $(.TARGET)

clean:
	rm $(TBIN)/*.x
