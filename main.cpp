
// C++/C Lib
#include <array>
#include <vector>
#include <string>
#include <cstdint>
#include <cfloat>
#include <stdexcept>
#include <iostream>

// APIs
#include <glad/glad.h>
#include <SDL3/SDL.h>


// Setup
#include "setup/callbacks.hpp"
#include "setup/window_manager.hpp"

// Scenes
#include "scenes/scene.hpp"



int main(){

	// SDL OpenGL Window Setup
    SDL_InitFlags initFlags = SDL_INIT_VIDEO | SDL_INIT_AUDIO;
    
    if ( !SDL_Init( initFlags ) ){

        std::cerr << "ERROR: SDL3 could not be initialised with flags: " << initFlags << "\n See error: " << "\n"; 
        std::cerr << "" << SDL_GetError() << "\n";

		SDL_ClearError();
		throw std::logic_error("SDL Loading Error");
    };

    WindowManager mainWindowManager = WindowManager(
        
        1920 * 0.4,
        1080 * 0.4,
        "C.H.E.E.S.E - SDL3/OpenGl"
    );




    // FPS & Performance

    bool running = true;    /*< Is the main loop currently running */

	uint8_t fps = 60;	/*< Frame rate of the game, how many frames to calculate per 1000 millisecs */
	uint64_t secondsPerFrame = 1000 / fps; /** < How many millseconds seconds 1 frame will take, at the current `fps` */

	uint64_t elapsedFrames = 0;	/*< Current number of frames passed */

	uint64_t previousTime = 0; 	/*< Start time of the last frame in milliseconds */
	uint64_t startTime = 0;		/*< Start time of the current frame in milliseconds */
	uint64_t endTime = 0;		/*< End time of the current frame in milliseconds */
	float deltaTime = 0;		/*< Time taken to complete a frame in milliseconds ( Including the delay induced by the frame cap of `fps` ) */
	

    // Debugging

	bool shouldLimitRuns = false;	/**< Should the game only run the loop once? */
	uint64_t totalRunLimit = 1;		/**< Number of runs */

	bool shouldDeactivate = false;		/**< Should the game set a timer to stop after a defined time has elapsed? */
	uint64_t deactivationStopwatch = 0;	/**< (Dont Change Manually!) Current stopwatch time passed */
	uint64_t deactivationTime = secondsPerFrame * 3;	/**< Time to stop the game afterwards in milliseconds. */

	glClearColor( 1.f, 0.f, 1.f, 1.f );
    SDL_GL_SetSwapInterval(0);
	

	while ( running ){

		/* FPS Management */
		elapsedFrames += 1;

		previousTime = startTime;
		startTime = SDL_GetTicks();

		deltaTime = startTime - previousTime; /** Time it took last frame to complete */

		// std::cout << "FPS: " << float( 1000 / deltaTime ) << "\n";
		// std::cout << "DT: " << float( deltaTime / 1000 ) << "\n";


		/* Poll events */

		SDL_Event event;

		while ( SDL_PollEvent( &event ) ){
			
			switch (event.type){
				
				case SDL_EVENT_WINDOW_CLOSE_REQUESTED:{

					running = false;
				}

				case SDL_EVENT_QUIT:{
	
					running = false;
				}


            }
        }

		/* Game Logic*/



		/* Rendering */

        glClear( GL_COLOR_BUFFER_BIT ); // Start



		SDL_GL_SwapWindow( mainWindowManager.getWindowPtr() ); // End


		/* FPS Management */

		endTime = SDL_GetTicks();

		// Raw time it took this frame to finish its tasks, before delaying due to the frame cap of `fps`.
		deltaTime = endTime - startTime;


		// Cap FPS
		if ( deltaTime < secondsPerFrame ){

			uint64_t delayTime = secondsPerFrame - deltaTime;
			SDL_Delay( delayTime );
		}	


		/* Auto-Closers */

		if ( shouldDeactivate ){
			
			deactivationStopwatch += deltaTime;

			if ( deactivationStopwatch >= deactivationTime ){
				running = false;
			}
		}
		if( shouldLimitRuns ){

			if ( elapsedFrames >= totalRunLimit ){
				running = false;
			}
		}
		
	}


	/* Debugging */

	// Prints debug info to the screen
	// std::cout << "\n\n" << "---------------| End Data |---------------" << "\n";

	// std::cout << "Total Frames: " << elapsedFrames << "\n";

	if (shouldLimitRuns){ 
		// std::cout << "Stopped after " << totalRunLimit << " frames, due to shouldLimitRuns" << "\n"; 
	}
	if (shouldDeactivate){ 
		// std::cout << "Stopped after " << deactivationTime << "seconds, due to shouldDeactivate" << "\n"; 
	}

	// std::cout << "------------------------------------------" << "\n";


    /* Quitting */

	// Closes SDL
	if ( shouldLimitRuns || shouldDeactivate ){
		// std::cout << "Press Any Key To Quit SDL... ";
		std::getchar(); 
	}

	SDL_Quit();


	// Closes Terminal
	// std::cout << "Press Any Key To Close The Terminal... ";
	std::getchar(); 

	return 0;
}
