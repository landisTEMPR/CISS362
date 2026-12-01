CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
HEADERS  = todo.h STL_util.h DFA.h NFA.h Regex.h CFG.h PDA.h

a.out: main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp -o a.out

run: a.out
	./a.out

clean:
	rm -rf a.out a.out.dSYM

.PHONY: run clean
