#pragma once

#include <string>
#include <cstdint>

#include "components/base_component.hpp"


/**
 * @brief Texture component for holding data in a square map. 
 * 
 * @details Stored at each position in the texture wall.
 */
class Texture : public Component {

private:

    std::uint8_t m_unit = -1;   /*< Texture's Unit. */
    std::uint8_t m_id = -1;     /*< Texture's Id. */
    std::string m_path = "";    /*< Texture's file path. */

public:

    // Constructors

    /**
     * @brief Default constructor for the texture.
     */
    Texture() = default;

    /**
     * @brief Creates a new texture struct, holding texture data.
     * 
     * @param name Name of the texture.
     * @param index Index of the component in the component's list.
     * @param texUnit Unit for the texture.
     * @param texId Id for the texture.
     * @param texPath File-path for the texture.
     */
    Texture(
        std::string name,
        unsigned int index,
        std::uint8_t texUnit,
        std::uint8_t texId,
        std::string texPath
    );

    /**
     * @brief Default destructor for the texture.
     */
    ~Texture() = default;

        
    // Component Functionality
    
    /**
     * @brief Runs only once, when this component is first initialised.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     */
    void awake( Entity*& entity ) override;

    /**
     * @brief Runs after the component is initialised, and when even scene is first run.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     */
    void start( Entity*& entity ) override;

    /**
     * @brief Runs every frame.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     */
    void update( Entity*& entity ) override;

    /**
     * @brief Runs when this component is deleted.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     */
    void end( Entity*& entity ) override;


    // Getters

    /**
     * @brief Getter for the texture's OpenGl texture unit.
     * 
     * @returns `std::uint8_t&` - Reference to a uint8 for the OpenGl texture unit.
     */
    std::uint8_t& getUnit();

    /**
     * @brief Getter for the texture's OpenGl texture id.
     * 
     * @returns `std::uint8_t&` - Reference to a uint8 for the OpenGl texture id.
     */
    std::uint8_t& getId();
    
    /**
     * @brief Getter for the textures file-path
     * 
     * @returns `std::string&` - Reference to a string for the textures file-path.
     */
    std::string& getPath();


    // Setters
    
    /**
     * @brief Setter for the texture's OpenGl texture unit.
     * 
     * @param unit Uint8 of the OpenGl texture unit.
     */
    void setUnit( std::uint8_t unit );

    /**
     * @brief Setter for the texture's OpenGl texture id.
     * 
     * @param id Uint8 of the OpenGl texture id.
     */
    void setId( std::uint8_t id );
    
    /**
     * @brief Setter for the textures file-path.
     * 
     * @param path String of the textures file-path.
     */
    void setPath( std::string path );

};