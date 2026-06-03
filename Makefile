OBJ:= $(patsubst %.c,%.o,$(wildcard *.c))
node.exe:$(OBJ)
	gcc -o $@ $^
clean:
	rm *.exe *.o