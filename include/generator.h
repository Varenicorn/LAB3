#pragma once
#include "container.h"
#include <stddef.h>

void generate_bank(Container *c, size_t n);
bool generate_via_llm(Container *c, size_t n);
