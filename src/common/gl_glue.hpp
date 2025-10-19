#pragma once

#include <glad/glad.h>

#include "types.hpp"

void glg_set_viewport_size(v2i size);
void glg_clear(v4 c);

bool glg_check_compile_success(GLuint shader, const char *src);
bool glg_check_link_success(GLuint prog);
GLuint glg_create_shader_program(const char *vs_src, const char *fs_src);
