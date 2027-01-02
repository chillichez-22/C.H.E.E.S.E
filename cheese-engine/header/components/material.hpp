#pragma once

#include <vector>
#include <string>
#include <optional>
#include <cstdint>

#include "components/base_component.hpp"
#include "components/shader.hpp"
#include "components/texture.hpp"
#include "maths/vector_3.hpp"
#include "maths/vector_4.hpp"
#include "files/texture_manager.hpp"


constexpr std::uint8_t DIFFUSE_TEXTURE = 0;   /*< Diffuse texture index. */
constexpr std::uint8_t SPECULAR_TEXTURE = 1;  /*< Specular texture index. */
constexpr std::uint8_t NORMAL_TEXTURE = 2;    /*< Normal texture index. */


/** 
 * @class Base material component with textures, to specify how a `Mesh` should be textured/coloured.
 */
class Material : public Component{

protected:

    /*< List of texture component Ids, for this material. 0 = Diffuse Unit | 1 = Specular Unit | 2 = Normal Unit. */
    std::vector< std::optional< unsigned int > > m_textures{ std::nullopt, std::nullopt, std::nullopt };  


public:

    // Constructors

    /**
     * @brief Default constructor for the material.
     */
    Material() = default;

    /**
     * @brief Constructor for a new material.
     * 
     * @param name Name of the material.
     * @param index Index of the component, in it's component list.
     * @param diffuseTexturePath Path to a diffuse texture.
     * @param specularTexturePath Path to a specular texture.
     * @param normalTexturePath Path to a normal texture.
     * @param name Name of the material.
     */
    Material(
        std::string name,
        unsigned int index,
        TextureManager& textureManager,
        std::string diffuseTexturePath,
        std::string specularTexturePath,
        std::string normalTexturePath
    );

    /**
     * @brief Destructor for the material.
     */
    ~Material();

    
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
    virtual void updateAllMaterialUniforms( 
        Shader* shaderPtr,
        TextureManager& textureManager
    );

    /**
     * @brief Updates the shader uniforms with this material's values. 
     * 
     * Should be called when rendering a entity, since the material and shader can/will be assigned to multiple shapes.
     * Adhering to a Entity Component Model (ECM).  
     */
    virtual void updateUniforms(
        Shader* shaderPtr,
        Matrix4x4<float> modelMatrix, 
        Matrix4x4<float> viewMatrix, 
        Matrix4x4<float> projectionMatrix,
        TextureManager& textureManager
    );


    // Getters

    /**
     * @brief Getter for a texture's id.
     * 
     * @param listIndex Index of the texture in the material's texture list. 
     * 
     * @returns `std::optional<int>` - Int optional of a texture component's id.
     */
    std::optional< unsigned int > getTexture( int listIndex );


    // Setters

    /**
     * @brief Setter for the Diffuse Map.
     * 
     * @param listIndex Index of the texture in the material's texture list. 
     * @param textureIndex Component index of the texture. 
     */
    void setTexture( 
        int listIndex, 
        unsigned int textureIndex
    );

    /**
     * @brief Frees a texture, and tells the shader not to use it anymore. 
     * 
     * @param listIndex Index of the texture in the material's texture list. 
     */
    void clearTexture( int listIndex );
    
};