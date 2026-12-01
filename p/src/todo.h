#ifndef TODO_H
#define TODO_H

#include <stdexcept>
#include <string>

// Placeholder for unfinished code. Calling an unfinished function throws, and
// the test harness in main.cpp reports it as [TODO] instead of crashing.
// Delete each TODO(...) line once you implement that function.
struct todo_error : public std::logic_error
{
    explicit todo_error(const std::string & what)
        : std::logic_error("TODO: " + what)
    {}
};

#define TODO(what) throw todo_error(what)

#endif
