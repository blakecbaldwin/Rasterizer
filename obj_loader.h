#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <fstream>
#include "file_util.h"

struct ObjVertex
{
    float x, y, z;
};
// Load an OBJ file and return a vector of floats representing the vertex data
inline std::vector<float> loadObj(std::string path)
{
    std::vector<ObjVertex> vertices;
    std::vector<float> vertexData;
    std::ifstream file(path);
    std::string line;
// Read the OBJ file line by line
    while (std::getline(file, line))
    {
        std::istringstream input(line);
        std::string type;
        input >> type;
        // Process vertex and face data
        if (type == "v")
        {
            ObjVertex vertex;
            input >> vertex.x >> vertex.y >> vertex.z;
            vertices.push_back(vertex);
        }
        // Process face data and convert to vertex data
        else if (type == "f")
        {
            std::string first, second, third, fourth;
            input >> first >> second >> third;
            std::vector<std::string> parts = split(first.c_str(), '/');
            int a = std::stoi(parts[0]) - 1;
            
            parts = split(second.c_str(), '/');
            int b = std::stoi(parts[0]) - 1;

            parts = split(third.c_str(), '/');
            int c = std::stoi(parts[0]) - 1;
            std::vector<int> triangleCorners = {a, b, c};

            // If a fourth vertex is present, create two triangles
            if (input >> fourth)
            {
                parts = split(fourth.c_str(), '/');
                int d = std::stoi(parts[0]) - 1;
                triangleCorners = {a, b, c, a, c, d};
            }
            // Add vertex data for each corner of the triangle(s)
            for (int index : triangleCorners)
            {
                vertexData.push_back(vertices[index].x);
                vertexData.push_back(vertices[index].y);
                vertexData.push_back(vertices[index].z);
                vertexData.push_back(0);
                vertexData.push_back(0);
                vertexData.push_back(0);
                vertexData.push_back(0);
                vertexData.push_back(1);
            }
        }
    }
    // Return the vertex data as a vector of floats
    return vertexData;
}

#endif
