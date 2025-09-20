#define STB_IMAGE_IMPLEMENTATION
#pragma once
#include <stdio.h>
#include <OpenGL/gl.h>
#include <GLUT/glut.h>
#include <iostream>
#include "stb_image.h"
using namespace std;

GLuint loadImage(const char* imagepath) {
    int width, height, nrChannels;

    // Flip image vertically (OpenGL expects image origin at bottom-left)
    stbi_set_flip_vertically_on_load(true);

    unsigned char* data = stbi_load(imagepath, &width, &height, &nrChannels, 0);
    if (!data) {
        cout << "Failed to load image: " << imagepath << endl;
        return 0;
    }

    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    GLenum format = GL_RGB;
    if (nrChannels == 4)
        format = GL_RGBA;
    else if (nrChannels == 1)
        format = GL_RED;

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
    return textureID;
}
