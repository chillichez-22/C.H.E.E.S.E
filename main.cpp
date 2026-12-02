/*

Main start for the C.H.E.E.S.E 


*/


// C++/C Lib
#include <stdexcept>
#include <iostream>

// APIs
#include <glad/glad.h>
#include <SDL3/SDL.h>

// Setup
#include "setup/gameloop.hpp"
#include "setup/window_manager.hpp"


int main(){


	// SDL Setup
    SDL_InitFlags initFlags = SDL_INIT_VIDEO | SDL_INIT_AUDIO;
    if ( !SDL_Init( initFlags ) ){

        std::cerr << "ERROR: SDL3 could not be initialised with flags: " << initFlags << "\n See error: " << "\n"; 
        std::cerr << "" << SDL_GetError() << "\n";

		SDL_ClearError();
		throw std::logic_error("SDL Loading Error");
    };

	// Window & OpenGl Context Setup 
    WindowManager mainWindowManager = WindowManager(
        
        1920 * 0.4,
        1080 * 0.4,
        "C.H.E.E.S.E - SDL3/OpenGl"
    );

	std::cout << "CPP version: " << __cplusplus << "\n";
	std::cout << "SDL3 version: " << SDL_GetVersion() << "\n";
    std::cout << "OpenGl version: " << glGetString( GL_VERSION ) << "\n";


	// Main game run
	runLoop( mainWindowManager );


	// Closes Terminal

	std::cout << "Press Any Key To Close The Terminal... ";
	std::getchar(); 

	return 0;
}
