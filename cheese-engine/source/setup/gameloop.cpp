
#include "setup/gameloop.hpp"


void runLoop(

    WindowManager& mainWindowManager
){

    Scene mainScene = Scene();

    Timings time = Timings();
    DebugTimings timeDebug = DebugTimings();

    SDL_GL_SetSwapInterval( 0 );


	glClearColor( 0.f, 0.f, 0.f, 1.f );	

    // Main loop start

    // Current state on the loop
    bool running = true; 
    while( running ){

        fpsStart( time );
        eventStart( running );        

        update( time.deltaTime, mainScene, mainWindowManager );
        render( time.deltaTime, mainScene, mainWindowManager );

        fpsEnd( time );
        running = debugEnd( time, timeDebug );
    }

    endLoop( time, timeDebug );
}



// Start

void fpsStart(
    Timings& time
){    
    time.previousTime = time.startTime;
    time.startTime = SDL_GetTicks();
    
    time.deltaTime = time.startTime - time.previousTime; // Time it took last frame to complete 
    
    time.elapsedFrames += 1;
    time.elapsedFrameTime += time.deltaTime;
};

void eventStart(

    bool& running
){
    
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

}



// Main loop

void update(
    
    std::float32_t& deltaTime,
    Scene& mainScene,
    WindowManager& mainWindowManager
){

};


void render(

    std::float32_t& deltaTime,
    Scene& mainScene,
    WindowManager& mainWindowManager
){

    glClear( GL_COLOR_BUFFER_BIT ); // Start

    mainScene.renderScene( deltaTime, mainWindowManager.getWindowPtr() );
    mainScene.renderUI( deltaTime, mainWindowManager.getWindowPtr() );

    SDL_GL_SwapWindow( mainWindowManager.getWindowPtr() ); // End
}




// End

void fpsEnd(
    Timings& time
){

    time.endTime = SDL_GetTicks();
    time.trueDeltaTime = time.endTime - time.startTime; 

    // Cap FPS
    if ( time.trueDeltaTime < time.nanosecondsPerFrame ){

        uint64_t delayTime = time.nanosecondsPerFrame - time.trueDeltaTime;
        SDL_Delay( delayTime );
    }	

};

bool debugEnd(
    Timings& time,
    DebugTimings& debugTime
){
    
    /* Auto-Closers */

    if ( debugTime.shouldDeactivate ){

        if ( time.elapsedFrameTime >= debugTime.deactivationTime ){
            
            return false;
        }
    }

    if( debugTime.shouldLimitRuns ){

        if ( time.elapsedFrames >= debugTime.totalRunLimit ){
            
            return false;
        }
    }
	
    return true;
}


////

void endLoop(
    Timings& time,
    DebugTimings& debugTime
){


	/* Debugging */

	// Prints debug info to the screen
	std::cout << "\n\n" << "---------------| End Data |---------------" << "\n";

	std::cout << "Total Frames: " << time.elapsedFrames << "\n";

	if ( debugTime.shouldLimitRuns ){ 
		std::cout << "Stopped after " << debugTime.totalRunLimit << " frames, due to shouldLimitRuns" << "\n"; 
	}
	if ( debugTime.shouldDeactivate ){ 
		std::cout << "Stopped after " << debugTime.deactivationTime << "seconds, due to shouldDeactivate" << "\n"; 
	}

	std::cout << "------------------------------------------" << "\n";



    /* Quitting */

	SDL_Quit();


}