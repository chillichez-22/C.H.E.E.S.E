#pragma once

// Barrell File for the Components

#include "components/base_component.hpp"
#include "components/blinn_phong_material.hpp"
#include "components/material.hpp"
#include "components/mesh.hpp"
#include "components/shader.hpp"
#include "components/texture.hpp"
#include "components/transform.hpp"



constexpr uint32_t TYPE_BIT = 10U;      /**< Allocated bits for the type of a component. */
constexpr uint32_t INDEX_BIT = 22U;     /**< Allocated bits for the index of a component. */

constexpr uint32_t TYPE_MASK = ( 1U << TYPE_BIT ) - 1;      /** Bit shift by `TYPE_BIT`. */
constexpr uint32_t INDEX_MASK = ( 1U << INDEX_BIT ) - 1;     /** Bit shift by `INDEX_BIT`. */


/**
 * @brief Type of the components we have.
 * 
 * Max number of components: `2^TYPE_BIT -1`
 */
enum class ComponentType : uint32_t{

    Component,
    BlinnPhongMaterial,
    Material,
    Mesh,
    Shader,
    Texture,
    Transform3D
};


/**
 * @brief Reference to a component with type and index.
 */
struct ComponentReference{

private:

    uint32_t m_packedTypeIndex; /** uint_10: Type, uint_22: Index. [ 1023 Types, 4,194,303 Indexes ] */

public:

    // Getters

    uint32_t getType();
    uint32_t getIndex();


    // Setter

    /**
     * @brief Setter for thetypetype of the component.
     * 
     * @param type Type to set. Max size: `TYPE_BIT` bits, or value `TYPE_MASK`.
     */
    void setType( uint32_t type );
    
    /**
     * @brief Setter for the index of the component.
     * 
     * @param index Index to set. Max size: `INDEX_BIT` bits, or value `INDEX_MASK`.
     */    
    void setIndex( uint32_t index );
};

