#ifndef TODO_H
#define TODO_H

#include <stdexcept>
#include <string>

/// @file todo.h
/// @brief Placeholder for unfinished code. Calling an unfinished function
///        throws, and the test harness in main.cpp reports it as [TODO]
///        instead of crashing.
///
/// Delete each TODO(...) line once you implement that function.

/// @brief The exception thrown by TODO(). Its message starts with "TODO: ".
struct todo_error : public std::logic_error
{
    explicit todo_error(const std::string & what)
        : std::logic_error("TODO: " + what)
    {}
};

/// @brief Marks an unfinished function: throws todo_error(@p what).
#define TODO(what) throw todo_error(what)

#endif
