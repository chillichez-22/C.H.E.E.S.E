#pragma once

#include <array>
#include <string>
#include <optional>
#include <glad/glad.h>

#include "components/texture.hpp"


constexpr unsigned int TEXTURE_WALL_SIZE = 64;
constexpr unsigned int TEXTURE_BOUND_SIZE = 64;


/**
 * @brief Static manager for textures and image files, used in rendering.
 */
class TextureManager{

private:

    unsigned int m_textureCount;    /*< Number of textures made, used to assign new TextureUnits. */
    std::array< std::optional<Texture>, TEXTURE_WALL_SIZE > m_textures;    /*< List of optionals of textures. */


private:

    /**
     * @brief Finds the next free space on the list and returns it's index for the TextureUnit.
     * 
     * Returns `-1` if a space could nt be allocated.
     * 
     * @returns `int` - Index of the next free space on the list.
     */
    std::optional<int> findNextSpaceOnTheWall();

    
    /**
     * @brief Loads a texture into OpenGL, and returns its unique index in the list.
     * 
     * @param path File path to the texture image.
     * 
     * @returns `int` - Texture unit, index location of the texture in the texture list.
     */
    int loadTexture( char const* path );


public:


    /** 
     * @brief Constructor for the texture manager. 
     */
    TextureManager();

    /**
     * @brief Deconstructor for the texture manager.
     */
    ~TextureManager();


    /**
     * @brief Loads and adds a texture to the texture list, so we can easily add and remove textures.
     * 
     * @param path File path to the texture image.
     * 
     * @returns `uint8` - Index of the list.
     */
    std::optional< unsigned int > addTexture( const char* path );

    /**
     * @brief Remove a texture from the texture list.
     * 
     * @param texIndex Index for the texture list.
     */
    void removeTexture( unsigned int texIndex );
    

    // Getter

    /**
     * @brief Gets a texture from the texture list using an index.
     * 
     * @param texIndex Index for the texture list.
     * 
     * @returns `std::optional< Texture >` - Optional of a texture.
     */
    std::optional< Texture > getTexture( int texIndex );

    /**
     * @brief Gets a texture from the texture list using a texture's OpenGl unit.
     * 
     * @param texUnit Unit for the list.
     * 
     * @returns `std::optional< Texture >` - Optional of a texture.
     */
    std::optional< Texture > getTextureFromUnit( int texUnit );

    /**
     * @brief Gets a texture from the texture list using a texture's OpenGl id.
     * 
     * @param texID OpenGl id of a texture.
     * 
     * @returns `std::optional< Texture >` - Optional of a texture.
     */
    std::optional< Texture > getTextureFromID( int texID );

    /**
     * @brief Gets a texture from the texture list using a texture's name.
     * 
     * @param texName Name of a texture.
     * 
     * @returns `std::optional< Texture >` - Optional of a texture.
     */
    std::optional< Texture > getTextureFromName( std::string texName );

};