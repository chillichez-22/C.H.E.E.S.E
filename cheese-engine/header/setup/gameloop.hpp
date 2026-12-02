#pragma once

// C++/C Lib
#include <array>
#include <vector>
#include <string>
#include <cstdint>
#include <stdfloat>
#include <stdexcept>
#include <iostream>

// APIs
#include <glad/glad.h>
#include <SDL3/SDL.h>

// Setup
#include "setup/window_manager.hpp"

// World
#include "world/scene.hpp"
#include "world/registry.hpp"



/**
 * @brief Timings for the game.
 */
struct Timings{

	std::uint8_t fps = 60;	/*< Frame rate of the game, how many frames to calculate per 1 second. */
	std::uint64_t nanosecondsPerFrame = 1'000'000'000ULL / fps; /** < How many nanoseconds seconds 1 frame will take, at the current `fps` */
    
	std::uint64_t previousTime = 0; 	/*< Start time of the last frame ( nanoseconds ) */
	std::uint64_t startTime = 0;		/*< Start time of the current frame ( nanoseconds ) */
	std::uint64_t endTime = 0;		    /*< End time of the current frame ( nanoseconds ) */
	std::float32_t deltaTime = 0;		/*< Time taken to complete a frame ( seconds )*/
    
	std::float32_t trueDeltaTime = 0;       /*< True frame time without delaying ( seconds )*/
	std::uint64_t elapsedFrames = 0;	    /*< Current number of frames passed */
	std::uint64_t elapsedFrameTime = 0;     /*< Current amount of frame-time passed ( nanoseconds ) */
};

/**
 * @brief Timings for debugging/testing.
 */
struct DebugTimings{

	bool shouldLimitRuns = false;	/*< Should the game only run the loop once? */
	uint64_t totalRunLimit = 1;		/*< Number of runs. */

	bool shouldDeactivate = false;		    /*< Should the game set a timer to stop after a defined time has elapsed? */
	uint64_t deactivationTime = 1'000'000'000ULL * 3ULL;  /*< Time until the game stops ( nanoseconds ). */
};


////

/**
 * @brief Runs the main gameplay loop.
 */
void runLoop(
    WindowManager& mainWindowManager
);


/* Loops every frame */

// Start

/**
 * @brief Calculates frame-rates and timing at the start of each frame.
 * 
 * @param time Time realted data for the game.
 */
void fpsStart(
    Timings& time
);

/**
 * @brief Does event starting logic.
 * 
 * @param running Current state of the game-loop.
 */
void eventStart(
    bool& running
);


// Main Loop

/**
 * @brief Updates objects in the `mainScene`.
 * 
 * @param deltaTime Time taken for the last frame ( nanoseconds ).
 * @param mainScene Scene object to update the objects inside.
 * @param mainWindowManager Window manager for the project.
 */
void update(

    std::float32_t& deltaTime,
    Scene& mainScene,
    WindowManager& mainWindowManager
); 

/**
 * @brief Renders objects in the `mainScene` onto the main window.
 * 
 * @param deltaTime Time taken for the last frame ( nanoseconds ).
 * @param mainScene Scene object to render the objects inside.
 * @param mainWindowManager Window manager for the project to draw onto.
 */
void render(
    std::float32_t& deltaTime,
    Scene& mainScene,
    WindowManager& mainWindowManager
);


// End

/**
 * @brief Calculates frame-rates and timing at the end of each frame.
 * 
 * @param time Time realted data for the game.
 */
void fpsEnd(
    Timings& time
);

/**
 * @brief Checks whether the loop should end for debugging. 
 * 
 * @param time Time realted data for the game.
 * @param debugTime Time realted data for debugging.
 * 
 * @returns `bool` - If the game loop should stop.
 */
bool debugEnd(
    Timings& time,
    DebugTimings& debugTime
);


////

/**
 * @brief Does end game-loop operations, like freeing memory, unbinding, destroying variables.
 * 
 * @param time Time realted data for the game.
 * @param debugTime Time realted data for debugging.
 */
void endLoop(
    Timings& time,
    DebugTimings& debugTime
);