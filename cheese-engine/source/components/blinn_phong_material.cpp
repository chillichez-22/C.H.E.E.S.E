#include "components/blinn_phong_material.hpp"


// Constructors

BlinnPhongMaterial::BlinnPhongMaterial(
    std::string name,
    unsigned int index,
    TextureManager& textureManger,
    std::string diffuseTexturePath,
    std::string specularTexturePath,
    std::string normalTexturePath
): 
    Material(
        name,
        index,
        textureManger,
        diffuseTexturePath,
        specularTexturePath,
        normalTexturePath
    )
{
    // Textures set in the Material constructor
}

BlinnPhongMaterial::BlinnPhongMaterial(
    std::string name,
    unsigned int index,
    Vector4 albedoColour,
    float specularPower,
    float specularIntensity,
    Vector3 fresnelColour,
    float fresnelPower,
    float fresnelIntensity
): 
    m_albedoColour( albedoColour),
    m_specularPower( specularPower ),
    m_specularIntensity( specularIntensity ),
    m_fresnelColour( fresnelColour ),
    m_fresnelPower( fresnelPower ),
    m_fresnelIntensity( fresnelIntensity )
{
    m_name = name;
    m_index = index;
}

BlinnPhongMaterial::~BlinnPhongMaterial(){}


// Component Functionality

void BlinnPhongMaterial::awake( Entity*& entity ){
    // Complete
}

void BlinnPhongMaterial::start( Entity*& entity ){
    // Complete
}

void BlinnPhongMaterial::update( Entity*& entity ){
    // Complete
}

void BlinnPhongMaterial::end( Entity*& entity ){
    // Complete
}


// Uniforms

void BlinnPhongMaterial::updateAllMaterialUniforms(
    Shader* shaderPtr,
    TextureManager& textureManger
){
    // Textures are set and the shader is used in the parent material class
    Material::updateAllMaterialUniforms( shaderPtr, textureManger );

    shaderPtr->setVec3(  "albedoColour", Vector3(m_albedoColour) );
    shaderPtr->setVec3(  "diffuseColour", m_diffuseColour );

    shaderPtr->setVec3(  "specularColour", m_specularColour );
    shaderPtr->setFloat( "specularPower", m_specularPower );
    shaderPtr->setFloat( "specularIntensity", m_specularIntensity );

    shaderPtr->setVec3(  "fresnelColour", m_fresnelColour );
    shaderPtr->setFloat( "fresnelPower", m_fresnelPower );
    shaderPtr->setFloat( "fresnelIntensity", m_fresnelIntensity );
}


// Getters

Vector4& BlinnPhongMaterial::getAlbedo(){ return m_albedoColour; }

Vector3& BlinnPhongMaterial::getDiffuse(){ return m_diffuseColour; }

Vector3& BlinnPhongMaterial::getSpecular(){ return m_specularColour; }

float& BlinnPhongMaterial::getSpecularPower(){ return m_specularPower; }

float& BlinnPhongMaterial::getSpecularIntensity(){ return m_specularIntensity; }

Vector3& BlinnPhongMaterial::getFresnel(){ return m_fresnelColour; }

float& BlinnPhongMaterial::getFresnelPower(){ return m_fresnelPower; }

float& BlinnPhongMaterial::getFresnelIntensity(){ return m_fresnelIntensity; }


// Setters

void BlinnPhongMaterial::setAlbedo( Vector4 colour ){ m_albedoColour = colour; }

void BlinnPhongMaterial::setDiffuse( Vector3 colour ){ m_diffuseColour = colour; }

void BlinnPhongMaterial::setSpecular( Vector3 colour ){ m_specularColour = colour; }

void BlinnPhongMaterial::setSpecularPower( float power ){ m_specularPower = power; }

void BlinnPhongMaterial::setSpecularIntensity( float intensity ){ m_specularIntensity = intensity; }

void BlinnPhongMaterial::setFresnel( Vector3 colour ){ m_fresnelColour = colour; }

void BlinnPhongMaterial::setFresnelPower( float power ){ m_fresnelPower = power; }

void BlinnPhongMaterial::setFresnelIntensity( float intensity ){ m_fresnelIntensity = intensity; }
