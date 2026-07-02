invertedsearch.exe : create_db.o display_db.o inverted_search.o main.o save_db.o search_db.o update_db.o
	gcc -o invertedsearch.exe create_db.o display_db.o inverted_search.o main.o save_db.o search_db.o update_db.o
	
create_db.o : create_db.c
	gcc -c create_db.c
display_db.o : display_db.c
	gcc -c display_db.c
inverted_search.o : inverted_search.c
	gcc -c inverted_search.c
main.o : main.c
	gcc -c main.c
save_db.o : save_db.c
	gcc -c save_db.c
search_db.o : search_db.c
	gcc -c search_db.c
update_db.o : update_db.c
	gcc -c update_db.c
clean:
	rm *.exe *.o