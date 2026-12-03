#pragma once

#include <cstdint>

// Forward Declarations
class Entity;
class Camera;
class Empty;


/**
 * @brief Types of the entitys we have.
 * 
 */
enum class EntityType : uint32_t{

    ENTITY,
    CAMERA,
    EMPTY
};



/**
 * @brief Converts the `Type` to an enum of that type.
 * 
 * Call `::value` for the conversion.
 * 
 * @tparam Type Type to convert into an enum
 */
template < typename Type >
struct EntityTypeToEnum;

/**
 * @brief Converts the `Enum` to a type of that enum.
 * 
 * Call `::value` for the conversion.
 * 
 * @tparam Enum Enum to convert into a type
 */
template < EntityType Enum >
struct EnumToEntityType;




// Entity Mappings

template<>
struct EntityTypeToEnum< Entity >{

    // Stores a const enum value

    // Conversion from type->enum
    static constexpr EntityType value = EntityType::ENTITY;    
};

template<>
struct EnumToEntityType< EntityType::ENTITY >{

    // Creates an alias to the type

    // Conversion from enum->type
    using value = Entity;    
};


template<>
struct EntityTypeToEnum< Camera >{

    static constexpr EntityType value = EntityType::CAMERA;    // Conversion from type->enum
};

template<>
struct EnumToEntityType< EntityType::CAMERA >{

    using value = Camera;    // Conversion from enum->type
};


template<>
struct EntityTypeToEnum< Empty >{

    static constexpr EntityType value = EntityType::EMPTY;    // Conversion from type->enum
};

template<>
struct EnumToEntityType< EntityType::EMPTY >{

    using value = Empty;    // Conversion from enum->type
};
