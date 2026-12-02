#pragma once

#include <string>

// Entity Component System
#include "entity/entity.hpp"
#include "components/components.hpp"


/**
 * @brief Public struct holding a vector of `registerType`s.
 * 
 * @tparam registerType Type that the register holds.
 */
template < typename registerType >
struct Register{

public:

    std::vector< registerType > m_register;     /**< Values of type: `registerType`. */
    std::vector< unsigned int > m_freeSpaces;   /**< Indexes of free spaces in the `m_register`. */

};


/**
 * @brief Class holding `Register`s of each of the `Entity` and `Component` class. 
 */
class Registry{

private:

    Register< Entity > m_entity_base;       /**< Register of entity: `Entity` ( Base Class ). */
    Register< Camera > m_entity_camera;     /**< Register of entity: `Camera`. */
    Register< Empty > m_entity_empty;       /**< Register of entity: `Empty`. */


    Register< Component > m_component_base;                         /**< Register of component: `Component` ( Base Class ). */
    Register< BlinnPhongMaterial > m_component_blinnPhongMaterial;  /**< Register of component: `BlinnPhongMaterial`. */
    Register< Material > m_component_material;                      /**< Register of component: `Material`. */
    Register< Mesh > m_component_mesh;                              /**< Register of component: `Mesh`. */
    Register< Shader > m_component_shader;                          /**< Register of component: `Shader`. */
    Register< Texture > m_component_texture;                        /**< Register of component: `Texture`. */
    Register< Transform3D > m_component_transform3D;                /**< Register of component: `Transform3D`. */


private:

    // Templated Helpers 

    /**
     * @brief Gets a pointer to a value from `ecsRegister` using an `index`.
     * 
     * 
     * @tparam T Type of entity/component for the `ecsRegister`.
     * 
     * @param ecsRegister Entity Component System Register to retrieve value from.
     * @param index Index of a value from the `ecsRegister`.
     * 
     * @returns `T*` - Pointer to a value from the `ecsRegister`.  
     */    
    template< typename T >
    T* getValue(  
        
        Register< T >& ecsRegister,
        unsigned int& index 
    ){

        // Index out of range
        if ( ecsRegister.m_register.size() <= index ){
            
            throw std::out_of_range( "ECS Register Out Of Range" );
            return nullptr;
        }

        
        // Checks if item is empty
        if ( ecsRegister.m_freeSpaces.size() <= 0 ){
            
            return &( ecsRegister.m_register[ index ] );
        }

        for ( int j = 0; j < ecsRegister.m_freeSpaces.size(); j++ ){
            
            if ( index == j ){

                return nullptr;
            }
        }
        
        // Not empty
        return &( ecsRegister.m_register[ index ] );
        

    };


    /**
     * @brief Gets a pointer to a value from `ecsRegister` using a `name`.
     * 
     * 
     * @tparam T Type of entity/component for the `ecsRegister`.
     * 
     * @param ecsRegister Entity Component System Register to retrieve value from.
     * @param name Name of a value from the `ecsRegister`.
     * 
     * @returns `T*` - Pointer to a value from the `ecsRegister`.  
     */        
    template< typename T >
    T* getValue(  
        
        Register< T >& ecsRegister,
        std::string& name 
    ){

        // No items in register
        if ( ecsRegister.m_register.size() <= 0 ){
            
            throw std::out_of_range("ECS Register Out Of Range");
            return nullptr;
        }


        for ( int i = 0; i < ecsRegister.m_register.size(); i++ ){

            // Checks if item is empty
            if ( ecsRegister.m_freeSpaces.size() > 0 ){
                
                for ( int j = 0; j < ecsRegister.m_freeSpaces.size(); j++ ){
                    
                    if ( i == j ){

                        return nullptr;
                    }
                }
            }

            // Checks if name matches
            if ( ecsRegister.m_register[i].getName() == name ){

                return &( ecsRegister.m_register[i] );
            }
        }

        std::cerr << "ERROR: Name: `" << name  << "` not found for any value in the register of type" << "T" << "\n";
        throw std::out_of_range("ECS Register Name Not Found");
        return nullptr;

    };



    /**
     * @brief Adds a new `value` into an `ecsRegister`.
     * 
     * 
     * @tparam T Type of entity/component for the `value` and `ecsRegister`.
     * 
     * @param ecsRegister Entity Component System Register to add the value into.
     * @param value Value to add into the `ecsRegister`.
     * 
     * @returns `unsigned int` - Index of the added `value` in the `ecsRegister` ( last index ).
     */
    template< typename T >
    unsigned int addValue( 

        Register< T >& ecsRegister,
        T value 
    ){

        // No free spaces
        if ( ecsRegister.m_freeSpaces.size() <= 0 ){
                
            ecsRegister.m_register.push_back( value );
            return ecsRegister.m_register.size() - 1;
        }

        // Doesn't really matter that we go backwards and don't take the first value
        unsigned int index = ecsRegister.m_freeSpaces.back();
        ecsRegister.m_freeSpaces.pop_back();

        ecsRegister.m_register[ index ] = value;
        return index;
    }

        
    /**
     * @brief Gets a value from `ecsRegister` using an `index`.
     * 
     * @tparam T Type of entity/component for the `ecsRegister`.
     * 
     * @param ecsRegister Entity Component System Register to remove value from.
     * @param index Index of a value to remove from the `ecsRegister`.
     */    
    template< typename T >
    void removeValue(  
        
        Register< T >& ecsRegister,
        unsigned int index 
    ){

        // Index out of range
        if ( ecsRegister.m_register.size() <= index ){
            
            throw std::out_of_range("ECS Register Out Of Range");
            return;
        }

        ecsRegister.m_register[ index ] = T();
        ecsRegister.m_freeSpaces.push_back( index );

    };



public:

    // Constructor

    /**
     * @brief Default constructor for a new registry. 
     */
    Registry() = default;
    
    /**
     * @brief Destructor for a registry. 
     */
    ~Registry() = default;



    // Getters

    /**
     * @brief Gets a pointer to a value of `entityType` using an `index`.
     * 
     * @attention It is recommended to get the entity by it's index, rather than by name, since this is slower.
     * 
     * @tparam entityType Type of the entity to retrieve.
     * @param index Index of the entity in the list.
     * 
     * @returns 
     * `entityType*` - Pointer to an entity of type `entityType` with the specified `index`. 
     * 
     * `nullptr` - Value with specified `index` is currently empty.
     * 
     * Example:
     *  
     * Entity* myEntityPtr = getEntity<Entity>( 50 );
     */
    template < typename entityType >
    entityType* getEntity( unsigned int& index );

    /**
     * @brief Gets a pointer to a value of `entityType` using a `name`.
     * 
     * @tparam entityType Type of the entity to retrieve.
     * @param name Name of the entity in the list.
     * 
     * @returns 
     * `entityType*` - Pointer to an entity of type `entityType` with the specified `name`. 
     * 
     * `nullptr` - Value with specified `name` is currently empty.
     * 
     * Example:
     *  
     * Entity* myEntityPtr = getEntity<Entity>( "entity_name" );
     */
    template < typename entityType >
    entityType* getEntity( std::string& name );


    /**
     * @brief Gets a pointer to a value of `componentType` using an `index`.
     * 
     * @tparam componentType Type of the component to retrieve.
     * @param index Index of the component in the list.
     * 
     * @returns 
     * `componentType*` - Pointer to a component of type `componentType` with the specified `index`. 
     * 
     * `nullptr` - Value with specified `index` is currently empty.
     * 
     * Example:
     *  
     * Component* myComponentPtr = getComponent<Component>( 50 );
     */
    template < typename componentType >
    componentType* getComponent( unsigned int& index );

    /**
     * @brief Gets a pointer to a value of `componentType` using a `name`.
     * 
     * @attention It is recommended to get the component by it's index rather than by name, since this is slower.
     * 
     * @tparam componentType Type of the component to retrieve.
     * @param name Name of the component in the list.
     * 
     * @returns 
     * `componentType*` - Pointer to a component of type `componentType` with the specified `name`. 
     * 
     * `nullptr` - Value with specified `name` is currently empty.
     * 
     * Example:
     *  
     * Component* myComponentPtr = getComponent<Component>( "component_name" );
     */
    template < typename componentType >
    componentType* getComponent( std::string& name );



    // Setters

    /**
     * @brief Adds a `value` into the `entityType`'s register.
     *
     * 
     * @tparam entityType Type of the entity to add.
     * @param value Value of `entityType` to add entity in the `entityType`'s register.
     * 
     * @returns `unsigned int` - Index of the `value` added. 
     */
    template < typename entityType >
    unsigned int addEntity( entityType value );

    /**
     * @brief Adds a `value` into the `componentType`'s register.
     *
     * 
     * @tparam componentType Type of the component to add.
     * @param value Value of `componentType` to add component in the `componentType`'s register.
     * 
     * @returns `unsigned int` - Index of the `value` added. 
     */
    template < typename componentType >
    unsigned int addComponent( componentType value );


    /**
     * @brief Removes an `entityType` from it's register, at the `index`.
     *
     * 
     * @tparam entityType Type of the entity to remove.
     * @param index Index of the entity in the list.
     */
    template < typename entityType >
    void removeEntity( unsigned int index );
    
    /**
     * @brief Removes a `componentType` from it's register, at the `index`.
     *
     * 
     * @tparam componentType Type of the component to remove.
     * @param index Index of the entity in the list.
     */
    template < typename componentType >
    void removeComponent( unsigned int index );


};