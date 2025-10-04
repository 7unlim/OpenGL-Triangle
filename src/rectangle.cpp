#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>

#include <glad/gl.h>      // glad2
#include <GLFW/glfw3.h>

static std::string read_file(const char* path) {
    std::ifstream f(path, std::ios::in | std::ios::binary);
    if (!f) throw std::runtime_error(std::string("Failed to open: ") + path);
    std::ostringstream ss; ss << f.rdbuf();
    return ss.str();
}

static GLuint compile_shader(GLenum type, const std::string& src) {
    GLuint id = glCreateShader(type);
    const char* csrc = src.c_str();
    glShaderSource(id, 1, &csrc, nullptr);
    glCompileShader(id);
    GLint ok = 0; glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint len = 0; glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len);
        glGetShaderInfoLog(id, len, nullptr, log.data());
        throw std::runtime_error(std::string(type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT")
                                 + " SHADER ERROR:\n" + log.data());
    }
    return id;
}

static GLuint link_program(GLuint vs, GLuint fs) {
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    GLint ok = 0; glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        GLint len = 0; glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len);
        glGetProgramInfoLog(prog, len, nullptr, log.data());
        throw std::runtime_error(std::string("LINK ERROR:\n") + log.data());
    }
    glDetachShader(prog, vs);
    glDetachShader(prog, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

static void framebuffer_size_callback(GLFWwindow*, int w, int h) {
    glViewport(0, 0, w, h);
}

int run_rectangle() {
    if (!glfwInit()) { std::cerr << "Failed to init GLFW\n"; return 1; }

    // macOS: request modern Core profile 4.1 + forward compatible
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Rectangle (EBO)", nullptr, nullptr);
    if (!window) { std::cerr << "Failed to create window\n"; glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad2 init (must be after context is current)
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        std::cerr << "Failed to load OpenGL via glad2\n";
        glfwDestroyWindow(window); glfwTerminate(); return 1;
    }

    std::cout << "GL_VERSION: "  << glGetString(GL_VERSION)  << "\n";
    std::cout << "GL_RENDERER: " << glGetString(GL_RENDERER) << "\n";

    // Rectangle geometry: 4 verts (pos.xyz + color.rgb) and 6 indices
    float vertices[] = {
        //    x      y     z      r     g     b
        -0.8f, -0.6f, 0.0f,   1.0f, 0.2f, 0.2f,  // 0 bottom-left
         0.8f, -0.6f, 0.0f,   0.2f, 1.0f, 0.2f,  // 1 bottom-right
         0.8f,  0.6f, 0.0f,   0.2f, 0.2f, 1.0f,  // 2 top-right
        -0.8f,  0.6f, 0.0f,   1.0f, 1.0f, 0.2f   // 3 top-left
    };
    unsigned int indices[] = { 0,1,2,  2,3,0 };

    GLuint vao=0, vbo=0, ebo=0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position -> location 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color -> location 1
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0); // (EBO binding stays recorded inside VAO)


    GLuint program = 0;
    try {
        std::string vs_src = read_file("shaders/triangle.vert");
        std::string fs_src = read_file("shaders/triangle.frag");
        GLuint vs = compile_shader(GL_VERTEX_SHADER,   vs_src);
        GLuint fs = compile_shader(GL_FRAGMENT_SHADER, fs_src);
        program = link_program(vs, fs);
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        glfwDestroyWindow(window); glfwTerminate(); return 1;
    }

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        glClearColor(0.05f, 0.06f, 0.09f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);

        glfwSwapBuffers(window);
    }

    glDeleteProgram(program);
    glDeleteBuffers(1, &ebo);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
