web:
	emcc cat.c -o cat.js -sEXPORTED_FUNCTIONS=_cat_reset,_cat_step,_cat_face,_cat_message -sEXPORTED_RUNTIME_METHODS=cwrap

test:
	gcc -Wall -Wextra -o test cat.c test.c