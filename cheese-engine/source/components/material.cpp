#include "components/material.hpp"

#include "files/texture_manager.hpp"


// Constructor

Material::Material(
    std::string name,
    unsigned int index,
    TextureManager& textureManger,
    std::string diffuseTexturePath,
    std::string specularTexturePath,
    std::string normalTexturePath
): 
    Component(
        name,
        index 
    )
{
    // Tries to load diffuse
    try{
        std::optional< unsigned int > tempDiffuse = textureManger.addTexture( diffuseTexturePath.c_str() );
        if ( tempDiffuse.has_value() ){

            m_textures[ DIFFUSE_TEXTURE ] = tempDiffuse;
        }
    }
    catch ( std::invalid_argument &e ){
        std::cout << "WARNING: Diffuse Texture: " << diffuseTexturePath << ", could not be found.";
    }
    catch ( std::length_error &e ){
        std::cout << "WARNING: Diffuse Texture: " << diffuseTexturePath << ", could not be loaded. ";
        std::cout << "Max Number of textures reached when trying to load diffuse texture ." << "\n";
    }

    // Tries to load specular
    try{
        std::optional< unsigned int > tempSpecular = textureManger.addTexture( specularTexturePath.c_str() );
        if ( tempSpecular.has_value() ){

            m_textures[ SPECULAR_TEXTURE ] = tempSpecular;
        }
    }
    catch ( std::invalid_argument &e ){
        std::cout << "WARNING: Specular Texture: " << specularTexturePath << ", could not be found.";
    }
    catch ( std::length_error &e ){ 
        std::cout << "WARNING: Specular Texture: " << specularTexturePath << ", could not be loaded. " ;
        std::cout << "Max Number of textures reached when trying to load specular texture ." << "\n";
    }

    // Tries to load normal
    try{
        std::optional< unsigned int > tempNormal = textureManger.addTexture( normalTexturePath.c_str() );
        if ( tempNormal.has_value() ){
            m_textures[ NORMAL_TEXTURE ] = tempNormal;
        }
    }
    catch ( std::invalid_argument &e ){
        std::cout << "WARNING: Normal Texture: " << normalTexturePath << ", could not be found.";
    }
    catch ( std::length_error &e ){
        std::cout << "WARNING: Normal Texture: " << normalTexturePath << ", could not be loaded. ";
        std::cout << "Max Number of textures reached when trying to load normal texture." << "\n";
    }
}

Material::~Material(){}


// Component Functionality

void Material::awake( Entity*& entity ){
    // Complete
}

void Material::start( Entity*& entity ){
    // Complete
}

void Material::update( Entity*& entity ){
    // Complete
}

void Material::end( Entity*& entity ){
    // Complete
}


// Uniforms

void Material::updateAllMaterialUniforms( 

    Shader* shaderPtr,
    TextureManager& textureManager
){
    shaderPtr->use();

    // Sets textures ( if we need them )
    for ( int t = 0; t < m_textures.size(); t++ ){
        if ( (m_textures[ t ].has_value() ) ){
            std::optional<Texture> tempTexture = textureManager.getTexture( m_textures[ t ].value() );

            if ( tempTexture.has_value() ){
                glBindTextureUnit( tempTexture.value().getUnit(), tempTexture.value().getId() );
            }
        }
    }
    
}


void Material::updateUniforms(
    Shader* shaderPtr,
    Matrix4x4<float> modelMatrix, 
    Matrix4x4<float> viewMatrix, 
    Matrix4x4<float> projectionMatrix,
    TextureManager& textureManager
){
    // Shader is used here
    updateAllMaterialUniforms( shaderPtr, textureManager );

    // Sets basic matrix 
    shaderPtr->setMat4( "modelMat", modelMatrix );
	shaderPtr->setMat4( "viewMat", viewMatrix );
	shaderPtr->setMat4( "projectionMat", projectionMatrix );
}


// Getters

std::optional< unsigned int > Material::getTexture( int listIndex ){
    // Checks if the texture is not in the list.
    if ( listIndex >= m_textures.size() ) {
       return std::nullopt;
    }
    
    return m_textures[listIndex]; 
}


// Setters

void Material::setTexture( 
    int listIndex, 
    unsigned int textureIndex
){
    // Checks if the index has already been set.
    if (listIndex >= m_textures.size()) {
        m_textures.resize( listIndex + 1, std::nullopt );
    }

    m_textures[ listIndex ] = std::optional< unsigned int>{ textureIndex };    
}

void Material::clearTexture( int listIndex ){ m_textures[ listIndex ] = std::nullopt; }

