#pragma once

#include <string>

#include "dynarray.h"

bool expectedInt(const std::string& key, int& value);
// Set-valued results are ascending; path-valued results retain route order.
bool expectedList(const std::string& key, IntList& values);
