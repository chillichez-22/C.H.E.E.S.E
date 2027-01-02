#pragma once

#include <string>

#include "world/register.hpp"
#include "entity/base_entity.hpp"


/**
 * @brief Base component class.
 */
class Component{

protected:

    std::string m_name = "";    /**< Component's name. */ 
    unsigned int m_index;       /*< Component's index in the list. */

public:


    // Constructor

    /**
     * @brief Default constructor for the component.
     */
    Component() = default;

    /**
     * @brief Constructor for a new component.
     * 
     * @param name Name of the component.
     * @param index Index of the component, in it's component list.
     * 
     */
    Component(
        std::string name,
        unsigned int index
    );

    /**
     * @brief Default destructor for the component.
     */
    ~Component() = default;


    /**
     * @brief Runs only once, when this component is first initialised.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     * 
     */
    virtual void awake( Entity*& entity );

    /**
     * @brief Runs after the component is initialised, and when even scene is first run.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     */
    virtual void start( Entity*& entity );

    /**
     * @brief Runs every frame.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     */
    virtual void update( Entity*& entity );

    /**
     * @brief Runs when this component is deleted.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     */
    virtual void end( Entity*& entity );

    
    // Getter

    /**
     * @brief Getter for the component's name.
     * 
     * @returns `string&` - Reference to a string, of the name of the component.
     */
    std::string& getName();

    /**
     * @brief Getter for the component's index.
     * 
     * @returns `unsigned int&` - Reference to an unsigned int, of the component's index.
     */
    unsigned int& getIndex();

    
    // Setter

    /**
     * @brief Setter for the component's name.
     * 
     * @param name String to set the name of the component.
     */
    void setName( std::string name );

    /**
     * @brief Setter for the component's index.
     * 
     * @param index Component's index.
     */
    void setIndex( unsigned int index );

};