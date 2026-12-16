CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
HEADERS  = todo.h STL_util.h DFA.h NFA.h Regex.h CFG.h PDA.h

a.out: main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp -o a.out

example.out: example.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) example.cpp -o example.out

run: a.out
	./a.out

example: example.out
	./example.out

# Rebuilds docs/automata_design.pdf and docs/api_reference.pdf.
# Needs doxygen and pdflatex.
docs:
	python docs/build_docs.py

clean:
	rm -rf a.out a.out.dSYM example.out example.out.dSYM

.PHONY: run example docs clean
