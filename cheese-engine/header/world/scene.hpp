#pragma once

#include <cstdint>
#include <stdfloat>
#include <string>

#include <SDL3/SDL.h>

#include "world/registry.hpp"


/**
 * @brief Scene where a world is stored.
 */
class Scene{

private:

    int m_index = -1;                   /**< Scene's index. */
    std::string m_name = "myNewScene";  /**< Scene's name. */
    
    Registry m_entityComponentSystem;   /**< Scene's ECS registry. */ 


public:

    // Constructors

    /**
     * @brief Default constructor for the scene.
     */
    Scene() = default;

    /**
     * @brief Default destructor for the scene.
     */
    ~Scene();


    // Rendering

    /**
     * Starts the rendering of entities in the scene.
     * 
     * @param deltaTime Delta time of the last frame.
     * @param windowPtr Pointer to the SDL3 window, to render on.
     */
    void renderScene( std::float32_t& deltaTime, SDL_Window* windowPtr );
    
    /**
     * Starts the rendering of the UI.
     * 
     * @param deltaTime Delta time of the last frame.
     * @param windowPtr Pointer to the SDL3 window, to render on.
     */
    void renderUI( std::float32_t& deltaTime, SDL_Window* windowPtr );



    // Getters

    /**
     * @brief Getter for the scene's index.
     * 
     * @returns `int&` - Reference to the scenes index.
     */
    int& getIndex();

    /**
     * @brief Getter for the scene's name.
     * 
     * @returns `string&` - Reference to the scenes unique name.
     */
    std::string& getName();

    /**
     * @brief Getter for the scene's Entity Component Systems ( ECS ) registry.
     * 
     * @returns `Registry&` - Reference to the scene's ECS registry.
     */
    Registry& getECS();


    // Setter

    /**
     * @brief Setter the scene's index. 
     * 
     * @param index New index to set.
     */
    void setIndex( int index );

    /**
     * @brief Setter for the scene's name. 
     * 
     * Used to help identify what scene we are currently working on.
     * 
     * @param name New name to set.
     */
    void setName( const char* name );

};

