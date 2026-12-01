
#include "setup/callbacks.hpp"


// Callbacks

void __stdcall Callbacks::Debug( 
    GLenum source, 
    GLenum type, 
    GLuint id, 
    GLenum severity, 
    GLsizei length, 
    const GLchar* message, 
    const void* userParam
){

    std::cout << "OpenGL Debug Message: \n" << message << "\n";

    // Stops the entire program is severity is Medium or High.
    if ( severity == GL_DEBUG_SEVERITY_MEDIUM || severity == GL_DEBUG_SEVERITY_HIGH ) {

        std::exit( EXIT_FAILURE );  // `std::exit` cannot be caught like throw can.
    }

};



void setCallbacks(){

    GLint contextFlags = 0;
    glGetIntegerv(GL_CONTEXT_FLAGS, &contextFlags);

    // Are we in debug mode, in the opengl context ?
    if (contextFlags & GL_CONTEXT_FLAG_DEBUG_BIT)
    {

        glEnable( GL_DEBUG_OUTPUT );
        glEnable( GL_DEBUG_OUTPUT_SYNCHRONOUS );
        

        glDebugMessageCallback( Callbacks::Debug, nullptr);

        // Ignores Low and notifications.
        glDebugMessageControl( GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE );
        glDebugMessageControl( GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_LOW, 0, nullptr, GL_FALSE );

    }
}
