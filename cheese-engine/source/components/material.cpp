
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
    
): Component(
    name,
    index
){

    m_textures[ DIFFUSE_TEXTURE ] = textureManger.addTexture( diffuseTexturePath.c_str() )->index;
    m_textures[ SPECULAR_TEXTURE ] = textureManger.addTexture( specularTexturePath.c_str() )->index;
    m_textures[ NORMAL_TEXTURE ] = textureManger.addTexture( normalTexturePath.c_str() )->index;
    

}


Material::~Material(){}


// Uniforms

void Material::updateAllMaterialUniforms( 

    Shader* shaderPtr,
    TextureManager& textureManager
){

    shaderPtr->use();


    // Sets textures ( if we need them )
    for ( int t = 0; t < m_textures.size(); t++ ){


        if ( (m_textures[ t ].has_value() ) ){
            
            Texture* tempTexture = textureManager.getTexture( m_textures[ t ].value() );

            glBindTextureUnit( tempTexture->unit, tempTexture->id );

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

// Textures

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


void Material::clearTexture( int listIndex ){

    m_textures[ listIndex ] = std::nullopt;    
}

