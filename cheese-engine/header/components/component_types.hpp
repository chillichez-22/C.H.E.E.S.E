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
constexpr std::array< ComponentType, 7 > AllComponentTypes = {

    ComponentType::COMPONENT,
    ComponentType::BLINN_PHONG_MATERIAL,
    ComponentType::MATERIAL,
    ComponentType::MESH,
    ComponentType::SHADER,
    ComponentType::TEXTURE,
    ComponentType::TRANSFORM3D
};


/**
 * @brief Converts the `Type` to an enum of that type.
 * 
 * Call `::value` for the conversion.
 * 
 * 
 * E.G: `ComponentTypeToEnum< Mesh >::value`
 * 
 * @tparam Type Type to convert into an enum
 * 
 */
template < typename Type >
struct ComponentTypeToEnum;

/**
 * @brief Converts the `Enum` to a type of that enum.
 * 
 * Call `::value` for the conversion.
 * 
 * 
 * E.G: `EnumToComponentType< ComponentType::MESH >::value`
 * 
 * 
 * @tparam Enum Enum to convert into a type
 */
template < ComponentType Enum >
struct EnumToComponentType;




// Component Mappings

template<>
struct ComponentTypeToEnum< Component >{

    // Stores a const enum value

    // Conversion from type->enum
    static constexpr ComponentType value = ComponentType::COMPONENT;    
};

template<>
struct EnumToComponentType< ComponentType::COMPONENT >{

    // Creates an alias to the type

    // Conversion from enum->type
    using value = Component;    
};



template<>
struct ComponentTypeToEnum< BlinnPhongMaterial >{

    static constexpr ComponentType value = ComponentType::BLINN_PHONG_MATERIAL; // Conversion from type->enum
};

template<>
struct EnumToComponentType< ComponentType::BLINN_PHONG_MATERIAL >{

    using value = BlinnPhongMaterial;   // Conversion from enum->type
};



template<>
struct ComponentTypeToEnum< Material >{

    static constexpr ComponentType value = ComponentType::MATERIAL;
};

template<>
struct EnumToComponentType< ComponentType::MATERIAL >{

    using value = Material;   // Conversion from enum->type
};



template<>
struct ComponentTypeToEnum< Mesh >{

    static constexpr ComponentType value = ComponentType::MESH;
};

template<>
struct EnumToComponentType< ComponentType::MESH >{

    using value = Mesh;   // Conversion from enum->type
};



template<>
struct ComponentTypeToEnum< Shader >{

    static constexpr ComponentType value = ComponentType::SHADER;
};

template<>
struct EnumToComponentType< ComponentType::SHADER >{

    using value = Shader;   // Conversion from enum->type
};



template<>
struct ComponentTypeToEnum< Texture >{

    static constexpr ComponentType value = ComponentType::TEXTURE;
};

template<>
struct EnumToComponentType< ComponentType::TEXTURE >{

    using value = Texture;   // Conversion from enum->type
};



template<>
struct ComponentTypeToEnum< Transform3D >{

    static constexpr ComponentType value = ComponentType::TRANSFORM3D;
};

template<>
struct EnumToComponentType< ComponentType::TRANSFORM3D >{

    using value = Transform3D;   // Conversion from enum->type
};



