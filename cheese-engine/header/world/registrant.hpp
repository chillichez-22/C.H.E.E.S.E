#pragma once

#include <cstdint>
#include <stdfloat>
#include <stdexcept>

#include "components/component_types.hpp"


constexpr uint32_t TYPE_BIT = 9U;       /**< Allocated bits for the type of a component. */
constexpr uint32_t INDEX_BIT = 23U;     /**< Allocated bits for the index of a component. */

constexpr uint32_t TYPE_MASK = ( 1U << TYPE_BIT ) - 1;      /**< Bit shift by `TYPE_BIT`. */
constexpr uint32_t INDEX_MASK = ( 1U << INDEX_BIT ) - 1;    /**< Bit shift by `INDEX_BIT`. */


/**
 * @brief Abstract class for a registry registrant.
 */
class Registrant{

private:

    uint32_t m_packedTypeIndex; /**< Packed type and index data. Layout: `TYPE_BIT` | `INDEX_BIT` [ No^ Types: `TYPE_MASK`; No^ Indexes: `INDEX_MASK` ] */


    // Setter

    /**
     * @brief Setter for the index.
     * 
     * @param index Index to set. Max size: `INDEX_BIT` bits, or value `INDEX_MASK`.
     */    
    void setIndex( uint32_t index );

    /**
     * @brief Setter for the type.
     * 
     * 
     * @param type Type to set. Max size: `TYPE_BIT` bits, or value `TYPE_MASK`.
     */
    void setType( ComponentType type );


public:

    // Getter

     /**
     * @brief Getter for the index.
     * 
     * @returns `uint32_t` - Type of the reference.
     */
    uint32_t getIndex();

    /**
     * @brief Getter for the type as the raw underlying uint32_t.
     *
     * Mainly used to bypass the static cast used in `getType()`
     * 
     * @returns `uint32_t` - Type of the reference.
     */
    uint32_t getRawType();


    /**
     * @brief Getter for the type.
     * 
     * @details 
     * Returns the enum index for either a `ComponentType` or `EntityType`.
     * 
     * 
     * @returns `ComponentType` - Type of the reference.
     */
    ComponentType getType();


};
