
#include "world/registrant.hpp"



// Entity Reference

EntityType EntityRegistrant::getType(){

    return static_cast<EntityType>( BaseRegistrant::getType() );    // Casts from am int to the actual enum value.
};

void EntityRegistrant::setType( EntityType type ){

    BaseRegistrant::setType( type );
};



// Component Reference

ComponentType ComponentRegistrant::getType(){

    return static_cast<ComponentType>( BaseRegistrant::getType() ); // Casts from am int to the actual enum value.
};

void ComponentRegistrant::setType( ComponentType type ){

    BaseRegistrant::setType( type );
};
