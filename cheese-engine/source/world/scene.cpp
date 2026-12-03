#include "world/scene.hpp"

Scene::~Scene(){

};

/* Getters */

int& Scene::getIndex(){

    return m_index;
}

std::string& Scene::getName(){

    return m_name;
}

Registry& Scene::getECS(){

    return m_entityComponentSystem;
}


/* Setters */

void Scene::setIndex( int index ){

    m_index = index;
}

void Scene::setName( const char* name ){

    m_name = name;
}