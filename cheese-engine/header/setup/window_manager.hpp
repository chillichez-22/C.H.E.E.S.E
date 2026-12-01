#pragma once

#include <string>
#include <iostream>

#include "glad/glad.h"
#include "SDL3/SDL.h"

#include "setup/callbacks.hpp"


/**
 * @brief Manager for the setup of the sdl, window, context 
 */
class WindowManager{

private:

    SDL_Window* m_windowPtr;    /*< Pointer to the SDL window. */
    SDL_GLContext m_context;    /*< SDL OpenGl context. */

public:

    /**
     * @brief Constructor for the window manager.
     * 
     * @param windowWidth, windowHeight Dimensions to initialise the window with.
     * @param windowTitle Title to initialise the window with.
     */
    WindowManager(

        unsigned int windowWidth,
	    unsigned int windowHeight,
	    std::string windowTitle
    );

    /**
     * @brief Destructor for the window manager.
     */
    ~WindowManager();


    // Getters

    /**
     * @brief Getter for the SDL window pointer.
     * 
     * @returns `SDL_Window*` - Pointer to the SDL Window.
     */
    SDL_Window* getWindowPtr();

    /**
     * @brief Getter for the SDL's OpenGl context.
     * 
     * @returns `SDL_GLContext&` - Reference to the SDL OpenGl context.
     */
    SDL_GLContext& getContext();

};
