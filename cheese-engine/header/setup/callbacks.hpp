#pragma once

#include <string>
#include <iostream>

#include <glad/glad.h>
#include <SDL3/SDL.h>

/**
 * @brief Struct holding functions to the callbacks.
 */
struct Callbacks{
    
    /**
     * @brief OpenGl message debug call back 
     */
    static void __stdcall Debug( 
        GLenum source, 
        GLenum type, 
        GLuint id, 
        GLenum severity, 
        GLsizei length, 
        const GLchar* message, 
        const void* userParam
    );

};


/**
 * @brief Sets OpenGL callbacks.
 */
void setCallbacks();