
#include "world/registrant.hpp"



ComponentType ComponentRegistrant::getType(){

    return static_cast<ComponentType>( BaseRegistrant::getType() ); // Casts from am int to the actual enum value.
};

void ComponentRegistrant::setType( ComponentType type ){

    BaseRegistrant::setType( type );
};
