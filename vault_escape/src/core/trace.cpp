#include "trace.h"

#include "graph.h"

#include <cstdarg>
#include <cstdio>
#include <stdexcept>

void TraceLog::add(const std::string& line) {
    lines_.push(line);
}

int TraceLog::size() const {
    return lines_.size();
}

const std::string& TraceLog::line(int i) const {
    return lines_[i];
}

void TraceLog::clear() {
    lines_.clear();
}

std::string fmt(const char* format, ...) {
    if (format == 0) {
        throw std::invalid_argument("fmt requires a format string");
    }

    va_list args;
    va_start(args, format);
    va_list sizeArgs;
    va_copy(sizeArgs, args);
    int length = std::vsnprintf(0, 0, format, sizeArgs);
    va_end(sizeArgs);
    if (length < 0) {
        va_end(args);
        throw std::runtime_error("fmt could not format the supplied arguments");
    }

    char* buffer = new char[static_cast<unsigned int>(length) + 1];
    int written = std::vsnprintf(buffer, static_cast<unsigned int>(length) + 1, format, args);
    va_end(args);
    if (written < 0 || written > length) {
        delete[] buffer;
        throw std::runtime_error("fmt could not format the supplied arguments");
    }

    std::string result(buffer, static_cast<unsigned int>(written));
    delete[] buffer;
    return result;
}

std::string intListToString(const Vec<int>& values) {
    std::string result("[");
    for (int i = 0; i < values.size(); ++i) {
        if (i > 0) {
            result += ", ";
        }
        result += fmt("%d", values[i]);
    }
    result += "]";
    return result;
}

std::string labelListToString(const Graph& graph, const Vec<int>& values) {
    std::string result("[");
    for (int i = 0; i < values.size(); ++i) {
        if (i > 0) {
            result += ", ";
        }
        result += graph.vertex(values[i]).label;
    }
    result += "]";
    return result;
}
