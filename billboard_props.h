// reusable function to draw a billboard sprite at a given position, facing the camera
#pragma once

#include <glad/glad.h>
#include <cmath>
// Draw a billboard sprite at the given position, facing the camera
inline void drawBillboard(unsigned int textureID, int modelPointer,
                          float cameraX, float cameraZ,
                          float x, float y, float z, float scale)
{
    // Calculate the angle between the camera and the sprite
    float angle = std::atan2(z - cameraZ, x - cameraX) + 3.14159265f / 2;
    float cosine = std::cos(angle) * scale;
    float sine = std::sin(angle) * scale;

    // position and size for this sprite
    float model[] = {
        cosine, 0, -sine, x,
        0, scale, 0, y,
        sine, 0, cosine, z,
        0, 0, 0, 1,
    };
    // Pick the texture and draw the sprite
    glBindTexture(GL_TEXTURE_2D, textureID);
    glUniformMatrix4fv(modelPointer, 1, GL_TRUE, model);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}
