CC=g++
CFLAGS=-I. -lm -g 
DEPS = *.h
OBJ = objPos.o objPosArrayList.o testCases.o

%.o: %.cpp $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

ALTester: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

test:	testALTester
testALTester:
# next line must start with a real TAB (ASCII 9)
	./run.sh

.PHONY: clean

clean:
	$(RM) *.o *.exe ALTester
	