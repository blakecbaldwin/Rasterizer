#pragma once

#include <GLFW/glfw3.h>
#include <cmath>
// Apply camera tilt based on user input
inline void applyCameraTilt(GLFWwindow *window, float view[], float yawCos, float yawSin)
{
    // Determine the tilt angle based on user input
    float tiltDegrees = 0;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        tiltDegrees += 1.5f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        tiltDegrees -= 1.5f;

    // Convert the angle for sin and cos
    float tiltRadians = tiltDegrees * 3.1415f / 180.0f;
    float cosine = std::cos(tiltRadians);
    float sine = std::sin(tiltRadians);
    float viewX = view[3];

    // Add the tilt to the view matrix
    view[0] = cosine * yawCos; 
    view[1] = sine;
    view[2] = -cosine * yawSin;
    view[3] = cosine * viewX;
    view[4] = -sine * yawCos;
    view[5] = cosine;
    view[6] = sine * yawSin;
    view[7] = -sine * viewX;
}
