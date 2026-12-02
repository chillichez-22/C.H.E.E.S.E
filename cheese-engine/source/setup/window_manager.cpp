
#include <exception>
#include "setup/window_manager.hpp"


// Constructors

WindowManager::WindowManager(

    unsigned int windowWidth,
	unsigned int windowHeight,
	std::string windowTitle
){

    // Using OpenGL 4.6
    SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, 4 );
    SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, 6 );

    // Defines atrributes for the OpenGl Context
    SDL_GL_SetAttribute( SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE );
    SDL_GL_SetAttribute( SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG );     // In debug mode


    // Screen Creation
    
	SDL_WindowFlags windowFlags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL; /*< Flag to pass into the window creation. */    

    // SDL Window
	m_windowPtr = SDL_CreateWindow(  

		windowTitle.c_str(), 
		windowWidth, 
		windowHeight, 
		windowFlags
	);
    if ( m_windowPtr == NULL ){

        
        std::cerr << "ERROR: SDL3 Window could not be created. See error: " << "\n"; 
        std::cerr << "" << SDL_GetError() << "\n";
        
        SDL_ClearError();
        throw std::logic_error("SDL Window Loading Error");
    }

    // SDL's OpenGl Context
    m_context = SDL_GL_CreateContext( m_windowPtr ); 
    if ( m_context == NULL ){

        
        std::cerr << "ERROR: SDL3 OpenGL Context could not be created. See error: " << "\n"; 
        std::cerr << "" << SDL_GetError() << "\n";
        
        SDL_ClearError();
        throw std::logic_error("SDL Context Loading Error");
    }

    // Binds window and context together
    if ( !SDL_GL_MakeCurrent( m_windowPtr, m_context) ){ 

        
        std::cerr << "ERROR: SDL3 OpenGL Context could not be set-up for rendering. See error: " << "\n"; 
        std::cerr << "" << SDL_GetError() << "\n";
        
        SDL_ClearError();
        throw std::logic_error("SDL Loading Error");
    }


    // Loads GLAD 
    // Glad is not loaded earlier, since it requires an OpenGl context to be loaded.
    if ( gladLoadGLLoader( ( GLADloadproc )SDL_GL_GetProcAddress ) == 0 ) {

        std::cerr << "ERROR: GLAD Loader failed to load OpenGL. See error: " << "\n";
        std::cerr << "" << glGetError() << "\n";

        throw std::logic_error("GLAD Loading Error");
    }


    // Sets all the callbacks
    setCallbacks();


}


WindowManager::~WindowManager(){

	SDL_DestroyWindow( m_windowPtr );
    m_windowPtr = nullptr;

    SDL_GL_DestroyContext( m_context );

};



// Getter

SDL_Window* WindowManager::getWindowPtr(){

    return m_windowPtr;
}

SDL_GLContext& WindowManager::getContext(){

    return m_context;
}
