#version 330 core

in vec3 pos;
in vec2 uv;
in vec3 normal;
in float height; // Receive the height from the vertex shader

out vec4 FragColor;

void main()
{
   FragColor = vec4((pos.x+1)/2, (pos.y+1)/2, 0.0f, 1.0f);
   // Define the bottom and top colors
   vec4 bottomColor = vec4(0.15, 0.4, 1.0, 1.0);
   vec4 topColor = vec4(1.0, 0.35, 0.7, 1.0);
   // Blend the two colors using height
   FragColor = bottomColor * (1 - height) + topColor * height;
}