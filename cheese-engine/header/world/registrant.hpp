#pragma once

#include <cstdint>
#include <stdfloat>
#include <stdexcept>

#include "entity/entity_types.hpp"
#include "components/component_types.hpp"


constexpr uint32_t TYPE_BIT = 9U;       /**< Allocated bits for the type of a component. */
constexpr uint32_t INDEX_BIT = 23U;     /**< Allocated bits for the index of a component. */

constexpr uint32_t TYPE_MASK = ( 1U << TYPE_BIT ) - 1;      /**< Bit shift by `TYPE_BIT`. */
constexpr uint32_t INDEX_MASK = ( 1U << INDEX_BIT ) - 1;    /**< Bit shift by `INDEX_BIT`. */


/**
 * @brief Abstract class for a registry registrant.
 */
class BaseRegistrant{

protected:

    uint32_t m_packedTypeIndex; /**< Packed type and index data. Layout: `TYPE_BIT` | `INDEX_BIT` [ No^ Types: `TYPE_MASK`; No^ Indexes: `INDEX_MASK` ] */

public:

    // Getter

     /**
     * @brief Getter for the index.
     * 
     * @returns `uint32_t` - Type of the reference.
     */
    uint32_t getIndex(){

        return ( m_packedTypeIndex & INDEX_MASK );
    };

    /**
     * @brief Getter for the type.
     * 
     * @details 
     * Returns the enum index for either a `ComponentType` or `EntityType`.
     * 
     * 
     * @returns `uint32_t` - Type of the reference.
     */
    uint32_t getType(){

        return ( m_packedTypeIndex & ( TYPE_MASK << INDEX_BIT ) );
    };


    // Setter

    /**
     * @brief Setter for the index.
     * 
     * @param index Index to set. Max size: `INDEX_BIT` bits, or value `INDEX_MASK`.
     */    
    void setIndex( uint32_t index ){

        if ( index > INDEX_MASK ){

            throw std::overflow_error( "Index Too Large" );
        }

        m_packedTypeIndex = m_packedTypeIndex & ( ~INDEX_MASK ); // Clears
        m_packedTypeIndex = m_packedTypeIndex || index; // Adds index
    };

    /**
     * @brief Setter for the type.
     * 
     * 
     * @tparam T Type of the reference. 
     * @param type Type to set. Max size: `TYPE_BIT` bits, or value `TYPE_MASK`.
     */
    template < typename T >
    void setType( T type ){

        uint32_t typeUint = static_cast<uint32_t>( type );

        if ( typeUint > TYPE_MASK ){

            throw std::overflow_error( "Type Too Large" );
        }

        m_packedTypeIndex = m_packedTypeIndex & ( ~( TYPE_MASK << INDEX_BIT ) ); // Clears
        m_packedTypeIndex = m_packedTypeIndex || ( typeUint << INDEX_BIT ); // Adds index
    };

};


/**
 * @brief Registrant to an entity with type and index.
 */
class EntityRegistrant : public BaseRegistrant{

public:

    // Getters

    /**
     * @brief Getter for the entity type.
     * 
     * @returns `uint32_t` - Type of the reference.
     * 
     */
    EntityType getType();


    // Setter

    /**
     * @brief Setter for the entity type.
     * 
     * @param type Type to set. Max size: `TYPE_BIT` bits, or value `TYPE_MASK`.
     * 
     */
    void setType( EntityType type );    
};

/**
 * @brief Registrant to a component with type and index.
 */
class ComponentRegistrant : public BaseRegistrant{

public:

    // Getters

    /**
     * @brief Getter for the component type.
     * 
     * @returns `uint32_t` - Type of the reference.
     * 
     */
    ComponentType getType();


    // Setter

    /**
     * @brief Setter for the component type.
     * 
     * @param type Type to set. Max size: `TYPE_BIT` bits, or value `TYPE_MASK`.
     * 
     */
    void setType( ComponentType type );    
};

