
#include <exception>
#include <iostream>

#include "files/texture_manager.hpp"



// Private

std::optional<int> TextureManager::findNextSpaceOnTheWall(){

	// Have all slots been taken ?
	if ( m_textureCount >= TEXTURE_WALL_SIZE ){

		return std::nullopt;
	}

	// Linearly loops through the wall
	for( int i = 0; i < m_textures.size(); i++ ){

		if ( m_textures[i].has_value() ){

			return std::optional<int>{ i };
		}
	}

	// I dont think this will ever be reached
	return std::nullopt;
}


int TextureManager::loadTexture( 
    const char* path 
){

	throw std::length_error("Path Not Found");

    return -1;
}



// Public

// Constructors

TextureManager::TextureManager(){

	m_textures.fill( std::nullopt );
	m_textureCount = 0;
}

TextureManager::~TextureManager(){}


// Texture Management 

std::optional< unsigned int > TextureManager::addTexture( const char* path ){

	std::string name = path;

	// Has the texture already been added?
	std::optional< Texture > allocatedTex = getTextureFromName( name );
	if ( allocatedTex.has_value() ){

		return allocatedTex.value().getIndex();
	}


	int textureID = loadTexture( path );

	// Gets a unit
	std::optional<int> textureIndex = findNextSpaceOnTheWall();
	if ( !textureIndex.has_value() ){

		std::cerr << "ERROR: Max space on the texture wall. Too many texture have been loaded.";
		throw std::length_error("Max Textures");
		return std::nullopt;
	};


    Texture newTex = Texture(
        name,
		textureIndex.value(),
        std::uint8_t( textureIndex.value() ),
        std::uint8_t( textureID ),
        path
    );

	m_textures[ textureIndex.value() ] = std::optional< Texture >{ newTex };

	return std::optional< unsigned int >{ textureIndex.value() };
	
}

void TextureManager::removeTexture( unsigned int texIndex ){

	// Does the texture exist ?
	if ( m_textures[ texIndex ].has_value() ){
		
		m_textures[ texIndex ] = std::nullopt;
	
		m_textureCount -= 1;
	}
};


// Getters

std::optional< Texture> TextureManager::getTexture( int texIndex ){

	return m_textures[ texIndex ];
}

std::optional< Texture> TextureManager::getTextureFromUnit( int texUnit ){

	int texCount = 0;

	for( int i = 0; i < TEXTURE_WALL_SIZE; i++ ){

		// All textures looped through
		if ( m_textureCount < texCount ){
			break;
		}

		// Texture empty
		if ( !m_textures[i].has_value() ){
			continue;
		}


		texCount++;

		if ( m_textures[i].value().getUnit() == texUnit ){
			return m_textures[i];
		}

	}

	return std::nullopt;
}

std::optional< Texture> TextureManager::getTextureFromID( int texID ){

	int texCount = 0;

	for( int i = 0; i < TEXTURE_WALL_SIZE; i++ ){

		// All textures looped through
		if ( m_textureCount < texCount ){
			break;
		}

		// Texture empty
		if ( !m_textures[i].has_value() ){
			continue;
		}


		texCount++;

		if ( m_textures[i].value().getId() == texID ){
			return m_textures[i];
		}

	}

	return std::nullopt;
}

std::optional< Texture> TextureManager::getTextureFromName( std::string texName ){

	int texCount = 0;

	for( int i = 0; i < TEXTURE_WALL_SIZE; i++ ){

		// All textures looped through
		if ( m_textureCount < texCount ){
			break;
		}

		// Texture empty
		if ( !m_textures[i].has_value() ){
			continue;
		}


		texCount++;

		if ( m_textures[i].value().getName() == texName ){
			return m_textures[i];
		}

	}

	return std::nullopt;
}
