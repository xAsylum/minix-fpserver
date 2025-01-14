#!/bin/sh

make || { echo make failed ; exit 1; } 

FILES="simple.x two_stores.x some_kills.x mass_kill.x wait_exit.x mass_waits.x wait_storage.x wait_signal.x"

for tf in $FILES
do
    echo -n "Test: " $tf " Result: "
	tbin/$tf $@ > /dev/null || { echo FAIL ; exit 1; }
    echo OK
done


