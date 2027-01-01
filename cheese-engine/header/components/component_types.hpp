#pragma once

#include <cstdint>
#include <array>

// Forward declarations
class Component;
class BlinnPhongMaterial;
class Material;
class Mesh;
class Shader;
class Texture;
class Transform3D;


/**
 * @brief List of the components we have.
 */
enum class ComponentType : uint32_t{

    COMPONENT,
    BLINN_PHONG_MATERIAL,
    MATERIAL,
    MESH,
    SHADER,
    TEXTURE,
    TRANSFORM3D,
    Count
};

//< Every type of component, so we can easily loop over them all
constexpr std::array< ComponentType, static_cast< int >( ComponentType::Count ) > AllComponentTypes = {

    ComponentType::COMPONENT,
    ComponentType::BLINN_PHONG_MATERIAL,
    ComponentType::MATERIAL,
    ComponentType::MESH,
    ComponentType::SHADER,
    ComponentType::TEXTURE,
    ComponentType::TRANSFORM3D
};

/**
 * Helper struct to convert from an enum of `ComponentType` to a corresponding class. 
 */
template< ComponentType E >      
struct EnumToType;

/**
 * Helper struct to convert from an enum of `ComponentType` to a corresponding class. 
 */
template< typename T >      
struct TypeToEnum;


// Binds the component type enum, to a c++ type
#define REGISTER_COMPONENT( enumValue, compType )  \
    template<> \
    struct EnumToType< enumValue > { using type = compType; }; \
    template<> \
    struct TypeToEnum< compType > { static constexpr ComponentType value = enumValue; } \



REGISTER_COMPONENT( ComponentType::COMPONENT,   Component );
REGISTER_COMPONENT( ComponentType::BLINN_PHONG_MATERIAL, BlinnPhongMaterial );
REGISTER_COMPONENT( ComponentType::MATERIAL,    Material );
REGISTER_COMPONENT( ComponentType::MESH,        Mesh );
REGISTER_COMPONENT( ComponentType::SHADER,      Shader );
REGISTER_COMPONENT( ComponentType::TEXTURE,     Texture );
REGISTER_COMPONENT( ComponentType::TRANSFORM3D, Transform3D );


// /**
//  * @brief Converts from a class to a `ComponentEnum`.
//  * 
//  * E.G:  
//  *  
//  *  `ComponentEnum MeshID = TypeToEnum< Mesh >;`
//  *  
//  *  `int MeshID = static_cast< int >( TypeToEnum< Mesh > );`
//  */
// template< typename T >
// inline constexpr ComponentType TypeToEnum = ComponentTypeToEnum<T>::value;

