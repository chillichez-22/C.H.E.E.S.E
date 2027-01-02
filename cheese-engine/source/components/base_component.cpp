#include "components/base_component.hpp"


// Constructor

Component::Component(
	std::string name,
	unsigned int index
):
    m_name( name ),
    m_index( index )
{
    // Complete
}


// Component Functionality

void Component::awake( Entity*& entity ){
    // Complete
}

void Component::start( Entity*& entity ){
    // Complete
}

void Component::update( Entity*& entity ){
    // Complete
}

void Component::end( Entity*& entity ){
    // Complete
}


// Getter

std::string& Component::getName(){ return m_name; }

unsigned int& Component::getIndex(){ return m_index; }


// Setter

void Component::setName( std::string name ){ m_name = name; }

void Component::setIndex( unsigned int index ){ m_index = index; }

