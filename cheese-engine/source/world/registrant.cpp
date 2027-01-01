
#include "world/registrant.hpp"


// Private setters

void Registrant::setIndex( uint32_t index ){

    if ( index > INDEX_MASK ){

        throw std::overflow_error( "Index Too Large" );
    }

    m_packedTypeIndex = m_packedTypeIndex & ( ~INDEX_MASK ); // Clears
    m_packedTypeIndex = m_packedTypeIndex | index; // Adds index
};


void Registrant::setType( ComponentType type ){

    uint32_t typeUint = static_cast<uint32_t>( type );

    if ( typeUint > TYPE_MASK ){

        throw std::overflow_error( "Type Too Large" );
    }

    m_packedTypeIndex = m_packedTypeIndex & ( ~( TYPE_MASK << INDEX_BIT ) ); // Clears
    m_packedTypeIndex = m_packedTypeIndex | ( typeUint << INDEX_BIT ); // Adds index
};

// Getters

uint32_t Registrant::getIndex(){

    return ( m_packedTypeIndex & INDEX_MASK );
};


uint32_t Registrant::getRawType(){

    return ( m_packedTypeIndex & ( TYPE_MASK << INDEX_BIT ) );
};

ComponentType Registrant::getType(){

    return static_cast< ComponentType >( m_packedTypeIndex & ( TYPE_MASK << INDEX_BIT ) );
};

