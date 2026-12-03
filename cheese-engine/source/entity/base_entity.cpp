
#include "entity/base_entity.hpp"
#include "world/registrant.hpp"

// Constructor

Entity::Entity(
	std::string name,
	unsigned int index
):
    m_name( name ),
    m_index( index )
{}


// Getter

std::string& Entity::getName(){ 
    
    return m_name; 
}

unsigned int& Entity::getIndex(){ 
    
    return m_index; 
}


// Setter

void Entity::setName( std::string name ){ 
    
    m_name = name; 
}

void Entity::setIndex( unsigned int index ){ 
    
    m_index = index; 
}

