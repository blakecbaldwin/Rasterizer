#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <compile_shader_program.h>
#include <iostream>
#include <cmath>

#include "file_util.h"
#include "triangleVertices.h"
#include "roomVertices.h"
#include "screenVertices.h"
#include "obj_loader.h"
#include "billboard_props.h"
#include "camera_tilt.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "load_texture.h"

using namespace std;

const char *vertexShaderSource = load_file("vertex.glsl");
const char *fragmentShaderTealSource = load_file("fragment.glsl");

const char *passthroughVertexShaderSource = load_file("passthroughVertex.glsl");
const char *backgroundFragmentShaderSource = load_file("backgroundFragment.glsl");

const char *foregroundFragmentShaderSource = load_file("foregroundFragment.glsl");

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "CRITICAL ERROR: Failed to initialize GLFW framework" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow *window = glfwCreateWindow(640, 480, "CSCI 4620", NULL, NULL);

    if (!window)
    {
        std::cerr << "CRITICAL ERROR: Failed to create OS Window via GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "CRITICAL ERROR: GLAD failed to map system OpenGL driver pointers" << std::endl;
        return -1;
    }

    unsigned int shaderProgramTriangle = compileShaderProgram(vertexShaderSource, fragmentShaderTealSource);
    unsigned int backgroundShaderProgramTriangle =
        compileShaderProgram(passthroughVertexShaderSource, backgroundFragmentShaderSource);
    unsigned int foregroundShaderProgramTriangle =
        compileShaderProgram(passthroughVertexShaderSource, foregroundFragmentShaderSource);

    const char *gradientVertexSource = load_file("gradient_vertex.glsl");
    const char *gradientFragmentSource = load_file("gradient_fragment.glsl");
    unsigned int shaderProgramMonkey = compileShaderProgram(gradientVertexSource, gradientFragmentSource);


    unsigned int crateTextureID = load_texture("./images/crate.png");
    unsigned int plantTextureID = load_texture("./images/potted_plant_64x64_claude.png");
    unsigned int handTextureID = load_texture("./images/hand_empty_64x64_claude.png");
    unsigned int pineTextureID = load_texture("./images/pine_trees/Tree - Pine 00.png");
    unsigned int widePineTextureID = load_texture("./images/pine_trees/Tree - Pine 04.png");

    // First object
    unsigned int VAO_Triangle, VBO_Triangle;
    glGenVertexArrays(1, &VAO_Triangle);
    glGenBuffers(1, &VBO_Triangle);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Triangle);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangleVertices), triangleVertices, GL_STATIC_DRAW);
    glBindVertexArray(VAO_Triangle);
    // positions
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    // uvs
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // normals
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Second object
    unsigned int VAO_Triangle_room, VBO_Triangle_room;
    glGenVertexArrays(1, &VAO_Triangle_room);
    glGenBuffers(1, &VBO_Triangle_room);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Triangle_room);
    glBufferData(GL_ARRAY_BUFFER, sizeof(roomVertices), roomVertices, GL_STATIC_DRAW);
    glBindVertexArray(VAO_Triangle_room);
    // positions
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    // uvs
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // normals
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Screen object
    unsigned int VAO_Triangle_screen, VBO_Triangle_screen;
    glGenVertexArrays(1, &VAO_Triangle_screen);
    glGenBuffers(1, &VBO_Triangle_screen);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Triangle_screen);
    glBufferData(GL_ARRAY_BUFFER, sizeof(screenVertices), screenVertices, GL_STATIC_DRAW);
    glBindVertexArray(VAO_Triangle_screen);

    // uvs
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)(0 * sizeof(float)));
    glEnableVertexAttribArray(0);

    vector<float> modelVertices = loadObj("monkey.obj");
    unsigned int VAO_Monkey, VBO_Monkey;
    glGenVertexArrays(1, &VAO_Monkey);
    glGenBuffers(1, &VBO_Monkey);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Monkey);
    glBufferData(GL_ARRAY_BUFFER, modelVertices.size() * sizeof(float), modelVertices.data(), GL_STATIC_DRAW);
    glBindVertexArray(VAO_Monkey);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    int monkeyModelPointer = glGetUniformLocation(shaderProgramMonkey, "modelToWorld");
    int monkeyViewPointer = glGetUniformLocation(shaderProgramMonkey, "worldToCamera");
    int monkeyProjectionPointer = glGetUniformLocation(shaderProgramMonkey, "projection");
    int monkeyClipPointer = glGetUniformLocation(shaderProgramMonkey, "toClippingSpace");

    int modelToWorldPointer = glGetUniformLocation(shaderProgramTriangle, "modelToWorld");
    int worldToCameraPointer = glGetUniformLocation(shaderProgramTriangle, "worldToCamera");
    int projectionPointer = glGetUniformLocation(shaderProgramTriangle, "projection");
    int toClippingSpacePointer = glGetUniformLocation(shaderProgramTriangle, "toClippingSpace");

    float nearPlane = .1f;
    float farPlane = 100.0f;

    float FOV = 45;
    FOV = 25;
    float radians = FOV / 360 * 2 * 3.14159265f;
    float aspectRatio = 800 / 600.0f;
    float top = nearPlane * tan(radians / 2);
    float right = top * aspectRatio;

    float modelToWorld[] = {
        1, 0, 0, 0,   //
        0, 1, 0, 0,   //
        0, 0, 1, -20, //
        0, 0, 0, 1,   //
    };

    float modelToWorld_monkey[] = {
        1, 0, 0, 3,
        0, 1, 0, 0,
        0, 0, 1, -20,
        0, 0, 0, 1,
    };

    // Rotate the object around z
    float rotationDegrees = 45.0f; // Rotation angle in degrees
    float rotationRadians = rotationDegrees * 3.14159265f / 180.0f;
    // Update the modelToWorld matrix to include rotation
    modelToWorld_monkey[0] = cos(rotationRadians);
    modelToWorld_monkey[1] = -sin(rotationRadians);
    modelToWorld_monkey[4] = sin(rotationRadians);
    modelToWorld_monkey[5] = cos(rotationRadians);

    float modelToWorld_room[] = {
        30, 0, 0,  0, //
        0,  1, 0,  0, //
        0,  0, 30, 0, //
        0,  0, 0,  1, //
    };

    float worldToCamera[] = {
        1, 0, 0, 0, //
        0, 1, 0, 0, //
        0, 0, 1, 0, //
        0, 0, 0, 1, //
    };

    float projection[] = {
        1,
        0,
        0,
        0, //
        0,
        1,
        0,
        0, //
        0,
        0,
        (nearPlane + farPlane),
        nearPlane * farPlane, //
        0,
        0,
        -1,
        0, //
    };

    float toClippingSpace[] = {
        nearPlane / right,
        0,
        0,
        0, //
        0,
        nearPlane / top,
        0,
        0, //
        0,
        0,
        -2 / (farPlane - nearPlane),
        -(farPlane + nearPlane) / (farPlane - nearPlane), //
        0,
        0,
        0,
        1, //
    };

    glEnable(GL_DEPTH_TEST);

    float camera_right_x = 1;
    float camera_right_z = 0;

    float camera_forward_x = 0;
    float camera_forward_z = -1;

    float camera_x = 0;
    float camera_z = 0;

    float speed = 3.f;

    float rotation = 0;

    double mouse_x = 0;
    double mouse_y = 0;
    bool last_hover = false;

    double lastTime = glfwGetTime();

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    while (!glfwWindowShouldClose(window))
    {
        // Game loop
        double now = glfwGetTime();
        float deltaTime = now - lastTime;
        lastTime = now;

        // rotation
        if (glfwGetWindowAttrib(window, GLFW_HOVERED))
        {
            double x;
            double y;
            glfwGetCursorPos(window, &x, &y);
            if (last_hover)
            {
                // rotation
                double delta_x = x - mouse_x;
                double delta_y = y - mouse_y;

                rotation -= delta_x * 6.f * deltaTime;
            }
            else
            {
            }
            last_hover = true;
            mouse_x = x;
            mouse_y = y;
        }
        else
        {
            last_hover = false;
        }

        float c = cos(rotation);
        float s = sin(rotation);

        camera_right_x = c;
        camera_right_z = -s;
        camera_forward_x = -s;
        camera_forward_z = -c;

        // Update
        speed = 3.0f;
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
            glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)
            speed = 6.0f;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        {
            camera_x -= camera_right_x * speed * deltaTime;
            camera_z -= camera_right_z * speed * deltaTime;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        {
            camera_x += camera_right_x * speed * deltaTime;
            camera_z += camera_right_z * speed * deltaTime;
        }
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        {
            camera_x += camera_forward_x * speed * deltaTime;
            camera_z += camera_forward_z * speed * deltaTime;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        {
            camera_x -= camera_forward_x * speed * deltaTime;
            camera_z -= camera_forward_z * speed * deltaTime;
        }

        // Camera position
        worldToCamera[3] = -(c * camera_x - s * camera_z);
        worldToCamera[11] = -(s * camera_x + c * camera_z);

        worldToCamera[0] = c;
        worldToCamera[2] = -s;

        worldToCamera[8] = s;
        worldToCamera[10] = c;

        applyCameraTilt(window, worldToCamera, c, s);

        // Draw
        glClearColor(0.f, 0.f, 0.f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Draw background
        glDisable(GL_DEPTH_TEST);
        glUseProgram(backgroundShaderProgramTriangle);
        glBindVertexArray(VAO_Triangle_screen);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glEnable(GL_DEPTH_TEST);

        glClear(GL_DEPTH_BUFFER_BIT);

        // First object
        glUseProgram(shaderProgramTriangle);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, plantTextureID);

        float billboard_x = modelToWorld[3];
        float billboard_z = modelToWorld[11];

        float offset_x = billboard_x - camera_x;
        float offset_z = billboard_z - camera_z;

        float angle = atan2(offset_z, offset_x);
        angle += 3.141 / 2;

        modelToWorld[0] = cos(angle);
        modelToWorld[2] = -sin(angle);
        modelToWorld[8] = sin(angle);
        modelToWorld[10] = cos(angle);

        glUniformMatrix4fv(modelToWorldPointer, 1, GL_TRUE, modelToWorld);
        glUniformMatrix4fv(worldToCameraPointer, 1, GL_TRUE, worldToCamera);
        glUniformMatrix4fv(projectionPointer, 1, GL_TRUE, projection);
        glUniformMatrix4fv(toClippingSpacePointer, 1, GL_TRUE, toClippingSpace);

        glBindVertexArray(VAO_Triangle);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // Second object
        glUseProgram(shaderProgramTriangle);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, crateTextureID);

        glUniformMatrix4fv(modelToWorldPointer, 1, GL_TRUE, modelToWorld_room);
        glUniformMatrix4fv(worldToCameraPointer, 1, GL_TRUE, worldToCamera);
        glUniformMatrix4fv(projectionPointer, 1, GL_TRUE, projection);
        glUniformMatrix4fv(toClippingSpacePointer, 1, GL_TRUE, toClippingSpace);

        glBindVertexArray(VAO_Triangle_room);
        glDrawArrays(GL_TRIANGLES, 0, 24);

        glUseProgram(shaderProgramTriangle);
        glActiveTexture(GL_TEXTURE0);
        glBindVertexArray(VAO_Triangle);

        // Plants inside the room
        drawBillboard(plantTextureID, modelToWorldPointer, camera_x, camera_z, -15, 0, -8, 0.9f);
        drawBillboard(plantTextureID, modelToWorldPointer, camera_x, camera_z, 12, 0, 17, 1.1f);

        // Trees outside the room
        drawBillboard(pineTextureID, modelToWorldPointer, camera_x, camera_z, -7, 4.4f, -38, 6);
        drawBillboard(widePineTextureID, modelToWorldPointer, camera_x, camera_z, 36, 3.05f, -11, 4.5f);
        drawBillboard(pineTextureID, modelToWorldPointer, camera_x, camera_z, 9, 4.4f, 38, 6);
        drawBillboard(widePineTextureID, modelToWorldPointer, camera_x, camera_z, -37, 3.05f, 8, 4.5f);

        glUseProgram(shaderProgramMonkey);
        glUniformMatrix4fv(monkeyModelPointer, 1, GL_TRUE, modelToWorld_monkey);
        glUniformMatrix4fv(monkeyViewPointer, 1, GL_TRUE, worldToCamera);
        glUniformMatrix4fv(monkeyProjectionPointer, 1, GL_TRUE, projection);
        glUniformMatrix4fv(monkeyClipPointer, 1, GL_TRUE, toClippingSpace);
        glBindVertexArray(VAO_Monkey);
        glDrawArrays(GL_TRIANGLES, 0, modelVertices.size() / 8);

        // Draw foreground
        glClear(GL_DEPTH_BUFFER_BIT);
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glUseProgram(foregroundShaderProgramTriangle);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, handTextureID);

        glBindVertexArray(VAO_Triangle_screen);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glDisable(GL_BLEND);
        glEnable(GL_DEPTH_TEST);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO_Triangle);
    glDeleteBuffers(1, &VBO_Triangle);
    glDeleteProgram(shaderProgramTriangle);

    glDeleteVertexArrays(1, &VAO_Monkey);
    glDeleteTextures(1, &pineTextureID);
    glDeleteTextures(1, &widePineTextureID);
    glDeleteBuffers(1, &VBO_Monkey);
    glDeleteProgram(shaderProgramMonkey);

    glfwTerminate();
    return 0;
}
