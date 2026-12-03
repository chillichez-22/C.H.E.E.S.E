#pragma once

#include <string>


/**
 * @brief Base component class.
 */
class Component{

protected:

    std::string m_name = "";   /**< Component's name. */ 
    unsigned int m_index;  /*< Component's index in the list. */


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
     */
    Component(
        std::string name,
        unsigned int index
    );

    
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