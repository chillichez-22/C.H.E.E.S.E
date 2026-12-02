
#include "world/registry.hpp"


/*

We define 

*/


// Entity

template <>
Entity* Registry::getEntity< Entity >( unsigned int& index ){

    return getValue( m_entity_base, index );
}

template <>
Entity* Registry::getEntity< Entity >( std::string& name ){

    return getValue( m_entity_base, name );
}

template <>
unsigned int Registry::addEntity< Entity >( Entity value ){

    return addValue( m_entity_base, value );
}

template <>
void Registry::removeEntity< Entity >( unsigned int index ){

    removeValue( m_entity_base, index );
}



// Camera

template <>
Camera* Registry::getEntity< Camera >( unsigned int& index ){

    return getValue( m_entity_camera, index );
}

template <>
Camera* Registry::getEntity< Camera >( std::string& name ){

    return getValue( m_entity_camera, name );
}

template <>
unsigned int Registry::addEntity< Camera >( Camera value ){

    return addValue( m_entity_camera, value );
}

template <>
void Registry::removeEntity< Camera >( unsigned int index ){

    removeValue( m_entity_camera, index );
}



// Empty

template <>
Empty* Registry::getEntity< Empty >( unsigned int& index ){

    return getValue( m_entity_empty, index );
}

template <>
Empty* Registry::getEntity< Empty >( std::string& name ){

    return getValue( m_entity_empty, name );
}

template <>
unsigned int Registry::addEntity< Empty >( Empty value ){

    return addValue( m_entity_empty, value );
}

template <>
void Registry::removeEntity< Empty >( unsigned int index ){

    removeValue( m_entity_empty, index );
}






// Component

template <>
Component* Registry::getComponent< Component >( unsigned int& index ){

    return getValue( m_component_base, index );
}

template <>
Component* Registry::getComponent< Component >( std::string& name ){

    return getValue( m_component_base, name );
}

template <>
unsigned int Registry::addComponent< Component >( Component value ){

    return addValue( m_component_base, value );
}

template <>
void Registry::removeComponent< Component >( unsigned int index ){

    removeValue( m_component_base, index );
}



// BlinnPhongMaterial

template <>
BlinnPhongMaterial* Registry::getComponent< BlinnPhongMaterial >( unsigned int& index ){

    return getValue( m_component_blinnPhongMaterial, index );
}

template <>
BlinnPhongMaterial* Registry::getComponent< BlinnPhongMaterial >( std::string& name ){

    return getValue( m_component_blinnPhongMaterial, name );
}

template <>
unsigned int Registry::addComponent< BlinnPhongMaterial >( BlinnPhongMaterial value ){

    return addValue( m_component_blinnPhongMaterial, value );
}

template <>
void Registry::removeComponent< BlinnPhongMaterial >( unsigned int index ){

    removeValue( m_component_blinnPhongMaterial, index );
}



// Material

template <>
Material* Registry::getComponent< Material >( unsigned int& index ){

    return getValue( m_component_material, index );
}

template <>
Material* Registry::getComponent< Material >( std::string& name ){

    return getValue( m_component_material, name );
}

template <>
unsigned int Registry::addComponent< Material >( Material value ){

    return addValue( m_component_material, value );
}

template <>
void Registry::removeComponent< Material >( unsigned int index ){

    removeValue( m_component_material, index );
}



// Mesh

template <>
Mesh* Registry::getComponent< Mesh >( unsigned int& index ){

    return getValue( m_component_mesh, index );
}

template <>
Mesh* Registry::getComponent< Mesh >( std::string& name ){

    return getValue( m_component_mesh, name );
}

template <>
unsigned int Registry::addComponent< Mesh >( Mesh value ){

    return addValue( m_component_mesh, value );
}

template <>
void Registry::removeComponent< Mesh >( unsigned int index ){

    removeValue( m_component_mesh, index );
}



// Shader

template <>
Shader* Registry::getComponent< Shader >( unsigned int& index ){

    return getValue( m_component_shader, index );
}

template <>
Shader* Registry::getComponent< Shader >( std::string& name ){

    return getValue( m_component_shader, name );
}

template <>
unsigned int Registry::addComponent< Shader >( Shader value ){

    return addValue( m_component_shader, value );
}

template <>
void Registry::removeComponent< Shader >( unsigned int index ){

    removeValue( m_component_shader, index );
}



// Texture

template <>
Texture* Registry::getComponent< Texture >( unsigned int& index ){

    return getValue( m_component_texture, index );
}

template <>
Texture* Registry::getComponent< Texture >( std::string& name ){

    return getValue( m_component_texture, name );
}

template <>
unsigned int Registry::addComponent< Texture >( Texture value ){

    return addValue( m_component_texture, value );
}

template <>
void Registry::removeComponent< Texture >( unsigned int index ){

    removeValue( m_component_texture, index );
}



// Transform3D

template <>
Transform3D* Registry::getComponent< Transform3D >( unsigned int& index ){

    return getValue( m_component_transform3D, index );
}

template <>
Transform3D* Registry::getComponent< Transform3D >( std::string& name ){

    return getValue( m_component_transform3D, name );
}

template <>
unsigned int Registry::addComponent< Transform3D >( Transform3D value ){

    return addValue( m_component_transform3D, value );
}
template <>
void Registry::removeComponent< Transform3D >( unsigned int index ){

    removeValue( m_component_transform3D, index );
}
