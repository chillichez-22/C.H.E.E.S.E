#include "world/scene.hpp"

Scene::~Scene(){

};


/* Rendering */

void Scene::renderScene( std::float32_t& deltaTime, SDL_Window* windowPtr ){

    // for each entity

    // Get Transform3D
    // Get Mesh
    // Get Material
    // Get Texture
    // Get Shader
}


void Scene::renderUI( std::float32_t& deltaTime, SDL_Window* windowPtr ){

    
}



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