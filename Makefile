all:
	g++ -c cat_ui.cpp -o cat_ui.o
	gcc sentinel.c cat_ui.o -lstdc++ -o sentinel_cat
