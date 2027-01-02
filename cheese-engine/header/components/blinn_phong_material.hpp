#pragma once

#include "components/base_component.hpp"
#include "components/material.hpp"


/**
 * @brief Material component with properties for blinn-phong lighting.
 */
class BlinnPhongMaterial : public Material{

private:

    Vector4 m_albedoColour{ 0.f };   /*< Base albedo colour. */

    Vector3 m_diffuseColour{ 0.f };   /*< Base diffuse colour, typically set to black {0.f, 0.f, 0.f}.*/

    Vector3 m_specularColour{ 1.f };  /*< Base specular colour, typically set to white {1.0, 1.0, 1.0}.*/  
    float m_specularPower = 16;         /*< Power of the specular contribution. */
    float m_specularIntensity = 0.8f;   /*< Intensity of the specular. */

    Vector3 m_fresnelColour{ 1.f }; /*< Base fresnel colour. */ 
    float m_fresnelPower = 4.f;             /*< Power of the fresnel. */
    float m_fresnelIntensity = 4.f;     /*< Intensity of the fresnel. */
    

public:

    // Constructors

    /**
     * @brief Default constructor for a blinn phong material.
     */
    BlinnPhongMaterial() = default;

    /**
     * @brief Constructor for a new blinn phong material.
     * 
     * @param name Name of the blinn phong material.
     * @param index Index of the component, in it's component list.
     * @param diffuseTexturePath Path to a diffuse texture.
     * @param specularTexturePath Path to a specular texture.
     * @param normalTexturePath Path to a normal texture.
     */
    BlinnPhongMaterial(
        std::string name,
        unsigned int index,
        TextureManager& textureManger,
        std::string diffuseTexturePath,
        std::string specularTexturePath,
        std::string normalTexturePath
    );

    /**
     * @brief Constructor for a new blinn phong material.
     * 
     * @param name Name of the blinn phong material.
     * @param index Index of the component, in it's component list. 
     * @param albedoColour Base material colour, if shone in flat white lighting.
     * @param specularPower Power of the specular, lower = brighter & smaller.
     * @param specularIntensity Brightness factor for the specular component.
     * @param fresnelColour Colour for the fresnel lighting.
     * @param fresnelPower Power of the fresnel.
     * @param fresnelIntensity Brightness factor for the fresnel component.
     *
     */
    BlinnPhongMaterial(
        std::string name,
        unsigned int index,
        Vector4 albedoColour,
        float specularPower,
        float specularIntensity = 1.f,
        Vector3 fresnelColour = Vector3(1.f),
        float fresnelPower = 1.f,
        float fresnelIntensity = 1.f
    );

    /**
     * @brief Destructor for the material.
     */
    ~BlinnPhongMaterial();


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


    // Uniforms

    /**
     * @brief Updates every material-uniform in this material's shader.
     * 
     * Should be called when updating the materials uniforms, since the shader can/will be assigned to multiple materials.
     * Adhering to a Entity Component Model (ECM).  
     */
    void updateAllMaterialUniforms( 
        Shader* shaderPtr, 
        TextureManager& textureManger
    ) override;


    // Getters
    
    /**
     * @brief Getter for the albedo colour.
     * 
     * @returns `Vector4&` - Reference to a Vector4, containing the RGBA colour value.
     */
    Vector4& getAlbedo();

    /**
     * @brief Getter for the diffuse colour.
     * 
     * @returns `Vector3&` - Reference to a Vector3, containing the RGB colour value.
     */
    Vector3& getDiffuse();

    /**
     * @brief Getter for the specular colour.
     * 
     * @returns `Vector3&` - Reference to a Vector3, containing the RGB colour value.
     */
    Vector3& getSpecular();

    /**
     * @brief Getter for the specular's power.
     * 
     * @returns `float&` - Reference to a float, of the power of the specular.
     */
    float& getSpecularPower();

    /**
     * @brief Getter for the specular's intensity.
     * 
     * @returns `float&` - Reference to a float, of the intensity of the specular.
     */
    float& getSpecularIntensity();

    /**
     * @brief Getter for the fresnel colour.
     * 
     * @returns `Vector3&` - Reference to a Vector3, containing the RGB colour value.
     */
    Vector3& getFresnel();

    /**
     * @brief Getter for the fresnel's power.
     * 
     * @returns `float&` - Reference to a float, of the power of the fresnel.
     */
    float& getFresnelPower();

    /**
     * @brief Getter for the fresnel's intensity.
     * 
     * @returns `float&` - Reference to a float, of the intensity of the fresnel.
     */
    float& getFresnelIntensity();
    

    // Setters   

    /**
     * @brief Setter for the albedo colour.
     * 
     * @param colour RGBA Colour to set. 
     * */    
    void setAlbedo( Vector4 colour );

    /**
     * @brief Setter for the diffuse colour.
     * 
     * @param colour RGB Colour to set.
     */
    void setDiffuse( Vector3 colour );

    /**
     * @brief Setter for the specular colour.
     * 
     * @param colour RGB Colour to set.
     */
    void setSpecular( Vector3 colour );

    /**
     * @brief Setter for the specular power.
     * 
     * @param contribution Contribution to set for the specular. 
     */    
    void setSpecularPower( float power );

    /**
     * @brief Setter for the specular intensity.
     * 
     * @param intensity Intensity to set for the specular. 
     */    
    void setSpecularIntensity( float intensity );

    /**
     * @brief Setter for the fresnel colour.
     * 
     * @param colour RGB Colour to set.
     */
    void setFresnel( Vector3 colour );

    /**
     * @brief Setter for the fresnel power.
     * 
     * @param contribution Contribution to set for the fresnel. 
     */    
    void setFresnelPower( float power );
    
    /**
     * @brief Setter for the fresnel intensity.
     * 
     * @param intensity Intensity to set for the fresnel. *
     */    
    void setFresnelIntensity( float intensity );

};