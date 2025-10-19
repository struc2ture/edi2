#include "renderer.hpp"

#include <glad/glad.h>

#include "../common/common.hpp"

#define MAX_VERTS 16384
#define VERT_STRIDE (sizeof(struct Vert))
#define VBO_SIZE (MAX_VERTS * VERT_STRIDE)

struct Vert
{
    v2 pos;
    v4 color;
};

globvar const char* vs_src =
    "#version 330 core\n"
    "layout(location = 0) in vec2 inPos;\n"
    "layout(location = 1) in vec4 inColor;\n"
    "out vec4 Color;\n"
    "void main()\n"
    "{\n"
    "    gl_Position = vec4(inPos, 0.0, 1.0);\n"
    "    Color = inColor;\n"
    "}\n";

globvar const char* fs_src =
    "#version 330 core\n"
    "in vec4 Color;\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "    FragColor = Color;\n"
    "}\n";

globvar GLuint vao = 0;
globvar GLuint vbo = 0;
globvar GLuint shader_program = 0;

globvar struct Vert vert_buf[MAX_VERTS];
globvar size_t vert_count = 0;

void renderer_init()
{
    shader_program = glg_create_shader_program(vs_src, fs_src);

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, VBO_SIZE, NULL, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, VERT_STRIDE, (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, VERT_STRIDE, (void*)offsetof(Vert, color));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void renderer_add_vert(v2 pos, v4 color)
{
    bassert(vert_count < MAX_VERTS);
    vert_buf[vert_count++] = {pos, color};
}

void renderer_draw()
{
    glUseProgram(shader_program);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    // TODO: Do I need to orphan buffer on windows?
    // glBufferData(GL_ARRAY_BUFFER, TRI_BUF_SIZE, NULL, GL_DYNAMIC_DRAW); // orphan
    glBufferSubData(GL_ARRAY_BUFFER, 0, vert_count * VERT_STRIDE, vert_buf);
    glDrawArrays(GL_TRIANGLES, 0, vert_count);
    vert_count = 0;
}
