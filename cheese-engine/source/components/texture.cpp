#include "components/texture.hpp"

// Constructors

Texture::Texture(
    std::string name,
    unsigned int index,
    std::uint8_t texUnit,
    std::uint8_t texId,
    std::string texPath
): 
    Component(
        name,
        index
    ),
    m_unit( texUnit ),
    m_id( texId ),
    m_path( texPath )
{
    // Complete
};


// Component Functionality

void Texture::awake( Entity*& entity ){
    // Complete
}

void Texture::start( Entity*& entity ){
    // Complete
}

void Texture::update( Entity*& entity ){
    // Complete
}

void Texture::end( Entity*& entity ){
    // Complete
}


// Getter

std::uint8_t& Texture::getUnit(){ return m_unit; }

std::uint8_t& Texture::getId(){ return m_id; }

std::string& Texture::getPath(){ return m_path; }


// Setters

void Texture::setUnit( std::uint8_t unit ){ m_unit = unit; }
void Texture::setId( std::uint8_t id ){ m_id = id; }
void Texture::setPath( std::string path ){ m_path = path; }
