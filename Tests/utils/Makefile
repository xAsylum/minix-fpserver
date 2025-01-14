all: retr.x retr_nb.x store.x store_nb.x store_p.x wait_for.x

retr.x: one_retr.c
	cc -I../inc $(.ALLSRC) -o $(.TARGET) 

retr_nb.x: one_retr_nb.c
	cc -I../inc $(.ALLSRC) -o $(.TARGET) 

store.x: one_store.c
	cc -I../inc $(.ALLSRC) -o $(.TARGET) 

store_nb.x: one_store_nb.c
	cc -I../inc $(.ALLSRC) -o $(.TARGET) 

store_p.x: one_store_pause.c
	cc -I../inc $(.ALLSRC) -o $(.TARGET) 

wait_for.x: wait_for.c
	cc -I../inc $(.ALLSRC) -o $(.TARGET) 

clean: 
	rm -f *.x
