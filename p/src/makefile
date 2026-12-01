CXX      = g++
# TODO: remove -Wno-unused-parameter once the stubs are filled in.
CXXFLAGS = -std=c++17 -Wall -Wextra -Wno-unused-parameter -g
HEADERS  = todo.h STL_util.h DFA.h NFA.h Regex.h CFG.h PDA.h

a.out: main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp -o a.out

run: a.out
	./a.out

clean:
	rm -rf a.out a.out.dSYM

.PHONY: run clean
