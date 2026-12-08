#pragma once

const float s = 30;

float roomVertices[] = {
    //Front Wall
    /*position*/ +1, +1, -1, /* uvs */ s, 0, /*normals*/ 0, 0, 1, // Vertex one
    /*position*/ -1, +1, -1, /* uvs */ 0, 0, /*normals*/ 0, 0, 1, // Vertex two
    /*position*/ +1, -1, -1, /* uvs */ s, 1, /*normals*/ 0, 0, 1, // Vertex three
    
    /*position*/ -1, +1, -1, /* uvs */ 0, 0, /*normals*/ 0, 0, 1, // Vertex two
    /*position*/ +1, -1, -1, /* uvs */ s, 1, /*normals*/ 0, 0, 1, // Vertex three
    /*position*/ -1, -1, -1, /* uvs */ 0, 1, /*normals*/ 0, 0, 1, // Vertex one

    //Back Wall
    /*position*/ +1, +1, +1, /* uvs */ s, 0, /*normals*/ 0, 0, 1, // Vertex one
    /*position*/ -1, +1, +1, /* uvs */ 0, 0, /*normals*/ 0, 0, 1, // Vertex two
    /*position*/ +1, -1, +1, /* uvs */ s, 1, /*normals*/ 0, 0, 1, // Vertex three
    
    /*position*/ -1, +1, +1, /* uvs */ 0, 0, /*normals*/ 0, 0, 1, // Vertex two
    /*position*/ +1, -1, +1, /* uvs */ s, 1, /*normals*/ 0, 0, 1, // Vertex three
    /*position*/ -1, -1, +1, /* uvs */ 0, 1, /*normals*/ 0, 0, 1, // Vertex one

    //Side Wall
    /*position*/-1, +1, +1,/* uvs */ s, 0, /*normals*/ 0, 0, 1, // Vertex one
    /*position*/-1, +1, -1,/* uvs */ 0, 0, /*normals*/ 0, 0, 1, // Vertex two
    /*position*/-1, -1, +1,/* uvs */ s, 1, /*normals*/ 0, 0, 1, // Vertex three
    
    /*position*/-1, +1, -1,/* uvs */ 0, 0, /*normals*/ 0, 0, 1, // Vertex two
    /*position*/-1, -1, +1,/* uvs */ s, 1, /*normals*/ 0, 0, 1, // Vertex three
    /*position*/-1, -1, -1,/* uvs */ 0, 1, /*normals*/ 0, 0, 1, // Vertex one

    //Side Wall
    /*position*/+1, +1, +1,/* uvs */ s, 0, /*normals*/ 0, 0, 1, // Vertex one
    /*position*/+1, +1, -1,/* uvs */ 0, 0, /*normals*/ 0, 0, 1, // Vertex two
    /*position*/+1, -1, +1,/* uvs */ s, 1, /*normals*/ 0, 0, 1, // Vertex three
    
    /*position*/+1, +1, -1,/* uvs */ 0, 0, /*normals*/ 0, 0, 1, // Vertex two
    /*position*/+1, -1, +1,/* uvs */ s, 1, /*normals*/ 0, 0, 1, // Vertex three
    /*position*/+1, -1, -1,/* uvs */ 0, 1, /*normals*/ 0, 0, 1, // Vertex one


};