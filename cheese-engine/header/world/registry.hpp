#pragma once

#include <string>
#include <memory>
#include <utility>

#include "world/register.hpp"
#include "entity/entity.hpp"
#include "components/components.hpp"
#include "components/component_types.hpp"


/**
 * @brief Class holding `Register`s of the `Entity` and each `Component` class. 
 */
class Registry{

private:

    Register< Entity > m_entities;  /**< Register of entities. */

    std::array< std::unique_ptr< BaseRegister >, std::size(AllComponentTypes) > m_components;   /**< Array of component register pointers, indexed by there type. */

    /**
     * @brief Helper function to create a new register for the `m_components` array.
     * 
     * @tparam componentType Type of the component register to create.
     */
    template< ComponentType componentType >
    void createRegister(){

        using actualType = typename EnumToType<componentType>::type;

        m_components[ static_cast< int >( componentType ) ] = std::make_unique< Register< actualType > >();
    }


public:


    // Constructor

    /**
     * @brief Constructor for a new registry.
     */
    Registry();
    

    /**
     * @brief Destructor for a registry. 
     */
    ~Registry() = default;


    // Getters

    /**
     * @brief Gets a pointer to a value of `type` using an `index`.
     * 
     * 
     * @param index Index of the entity in the list.
     * 
     * @returns 
     * `Entity*` - Pointer to an entity at the specified `index`. 
     * 
     * `nullptr` - Value with specified `index` is currently empty.
     * 
     * Example:
     *  
     * Entity* myEntityPtr = getEntity( ENTITY, 50 );
     */
    Entity* getEntity( unsigned int& index ){

        return ( m_entities.getValue( index ) );
    };

    /**
     * @brief Gets a pointer to a value of `type` using a `name`.
     * 
     * 
     * @attention It is recommended to get the entity by it's index, rather than by name, since this is slower.
     * 
     * @param name Name of the entity in the list.
     * 
     * @returns 
     * `Entity*` - Pointer to an entity with the specified `name`. 
     * 
     * `nullptr` - Value with specified `name` is currently empty.
     * 
     * Example:
     *  
     * Entity* myEntityPtr = getEntity( "entity_name" );
     */
    Entity* getEntity( std::string& name ){
        
        return ( m_entities.getValue( name ) );
    };

    /**
     * @brief Gets a list of pointers to every entity of type `Entity`.
     *
     * 
     * @returns
     * `std::vector< Entity* >` - List of pointers to every entity.
     */
    std::vector< Entity* > getEveryEntity(){

        std::vector< Entity* > ptrList = std::vector< Entity* >();

        // Register is empty
        if ( m_entities.getCount() <= 0 ){
            
            return ptrList;
        }
        
        ptrList.reserve( m_entities.getSize() );


        // Loops over each component, only adding values that are not marked for deletion

        Entity* valuePtr;

        for ( unsigned int i = 0; i < m_entities.getCount(); i++ ){
            
            valuePtr = m_entities.getValue( i );

            if ( valuePtr != nullptr ){

                ptrList.push_back( valuePtr );
            }
        }

        return ptrList;
    };


    /**
     * @brief Gets a pointer to a value of `type` using an `index`.
     * 
     * 
     * @tparam registerType Type of the component to retrieve.
     * @param type Type of the component register.
     * @param index Index of the component in the list.
     * 
     * @returns 
     * `registerType*` - Pointer to a component of type `type` with the specified `index`. 
     * 
     * `nullptr` - Value with specified `index` is currently empty.
     * 
     * Example:
     *  
     * Component* myComponentPtr = getComponent( COMPONENT, 50U );
     */
    template < typename registerType >
    registerType* getComponent( unsigned int& index ){

        // Gets the enum's type, and casts the underlying uint32 to an int
        int typeNum = static_cast< int >( TypeToEnum< registerType >::value );
        
        return static_cast< Register<registerType*> >( m_components[ typeNum ] )->getValue( index );
    };

    /**
     * @brief Gets a pointer to a value of `type` using a `name`.
     * 
     * 
     * @attention It is recommended to get the component by it's index rather than by name, since this is slower.
     * 
     * @tparam registerType Type of the component to retrieve.
     * @param type Type of the component register.
     * @param name Name of the component in the list.
     * 
     * @returns 
     * `registerType*` - Pointer to a component of type `type` with the specified `name`. 
     * 
     * `nullptr` - Value with specified `name` is currently empty.
     * 
     * Example:
     *  
     * Component* myComponentPtr = getComponent( COMPONENT, "component_name" );
     */
    template < typename registerType >
    registerType* getComponent( std::string& name ){

        // Gets the enum's type, and casts the underlying uint32 to an int
        int typeNum = static_cast< int >( TypeToEnum< registerType >::value );
        
        return static_cast< Register<registerType*> >( m_components[ typeNum ] )->getValue( name );
    };

    /**
     * @brief Gets a list of pointers to every component of type `registerType`.
     * 
     * 
     * @tparam registerType Type of the component to retrieve.
     * 
     * @returns
     * `std::vector< registerType* >*` - Pointer to a list of pointers to every component of type `registerType`.
     */
    template < typename registerType >
    std::vector< registerType* > getEveryComponent(){
    
        std::vector< registerType* > ptrList = std::vector< registerType* >();

        // Converts the tparam to an enum value, and finds the corresponding component register
        int typeNum = static_cast< int >( TypeToEnum< registerType >::value );
        Register< registerType* > registerObj = static_cast< Register<registerType*> >( m_components[ typeNum ] );
        
        // Register is empty
        if ( registerObj.getCount() <= 0 ){
            return ptrList;
        }
        ptrList.reserve( registerObj.getSize() );
        

        // Loops over each component, only adding values that are not marked for deletion
        registerType* valuePtr = nullptr;
        for ( int i = 0; i < registerObj.getCount(); i++ ){
            
            valuePtr = registerObj.getValue( i );
            if ( valuePtr != nullptr ){
                ptrList.push_back( valuePtr );
            }
        }

        return ptrList;
    };


    // Setters

    /**
     * @brief Adds a `value` into the `type`'s register.
     *
     * 
     * @tparam registerType Type of the entity to add.
     * @param type Type of the entity register.
     * @param value Value of `type` to add entity in the `type`'s register.
     * 
     * @returns `unsigned int` - Index of the `value` added. 
     */
    template < typename registerType >
    unsigned int addEntity(  registerType value ){

        return m_entities.addValue( value );

    };

    /**
     * @brief Adds a `value` into the `type`'s register.
     *
     * 
     * @tparam registerType Type of the component to add.
     * @param type Type of the component register.
     * @param value Value of `type` to add component in the `type`'s register.
     * 
     * @returns `unsigned int` - Index of the `value` added. 
     */
    template < typename registerType >
    unsigned int addComponent(  registerType value ){

        // Gets the enum's type, and casts the underlying uint32 to an int
        int typeNum = static_cast< int >( TypeToEnum< registerType >::value );

        return static_cast< Register<registerType*> >( m_components[ typeNum ] )->addValue( value );
    };


    /**
     * @brief Removes an `type` from it's register, at the `index`.
     *
     * 
     * @param type Type of the entity register.
     * @param index Index of the entity in the list.
     */
    template < typename registerType >
    void removeEntity( unsigned int index ){

        m_entities.removeValue( index );
    };
    
    /**
     * @brief Removes a `type` from it's register, at the `index`.
     *
     * 
     * @param type Type of the component register.
     * @param index Index of the entity in the list.
     */
    template < typename registerType >
    void removeComponent( unsigned int index ){

        // Gets the enum's type, and casts the underlying uint32 to an int
        int typeNum = static_cast< int >( TypeToEnum< registerType >::value );

        static_cast< Register<registerType*> >( m_components[ typeNum ] )->removeValue( index );
    };

};