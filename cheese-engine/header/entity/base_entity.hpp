#pragma once

#include <vector>
#include <string>

// Forward declaration
class BaseRegistrant;
class ComponentRegistrant;


/**
 * @brief Base entity class for gameobjects in the scene.
 */
class Entity{

protected:

    std::string m_name = "";   /**< Entity's name. */ 
    unsigned int m_index;  /**< Entity's index in the list. */


    std::vector< ComponentRegistrant > m_components;
    
public:

    /**
     * @brief Default constructor for a new entity.
     */
    Entity() = default;

    /**
     * @brief Constructor for a new entity.
     * 
     * @param name Name of the entity.
     * @param index Index of the entity, in it's entity list.
     */
    Entity(
        std::string name,
        unsigned int index
    );

    /**
     * @brief Destructor for an entity.
     */
    ~Entity() = default;


    // Getters

    /**
     * @brief Getter for the entity's name.
     * 
     * @returns `string&` - Reference to a string, of the name of the entity.
     */
    std::string& getName();

    /**
     * @brief Getter for the entity's index.
     * 
     * @returns `unsigned int&` - Reference to an unsigned int, of the entity's index.
     */
    unsigned int& getIndex();


    // Setters

    /**
     * @brief Setter for the entity's name.
     * 
     * @param name String to set the name of the entity.
     */
    void setName( std::string name );

    /**
     * @brief Setter for the entity's index.
     * 
     * @param index Entity's index.
     */
    void setIndex( unsigned int index );    
};