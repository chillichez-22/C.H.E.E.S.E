#pragma once

#include <string>

// Entity Component System
#include "entity/entity.hpp"
#include "components/components.hpp"

#include "entity/entity_types.hpp"
#include "components/component_types.hpp"



/**
 * @brief Abstract base register class.
 */
class BaseRegister{

public:

    // Constructor

    /**
     * @brief Default constructor for a new base register
     */
    BaseRegister() = default;
    
    /**
     * @brief Default destructor for the base register
     */
    ~BaseRegister() = default;

};


/**
 * @brief Public class holding a vector of `registerType`s.
 * 
 * @tparam registerType Type that the register holds.
 */
template < typename registerType >
class Register : public BaseRegister{

private:

    std::vector< registerType > m_register;     /**< Values of type: `registerType`. */
    std::vector< unsigned int > m_freeSpaces;   /**< Indexes of free spaces in the `m_register`. */


public:


    // Getters

    /**
     * @brief Gets a pointer to a value using an `index`.
     * 
     * 
     * @param index Index of a value from this register.
     * 
     * @returns 
     * `registerType*` - Pointer to a value.  
     * 
     * `nullptr` - Value not found.
     */    
    registerType* getValue( unsigned int& index ){

        // Index out of range
        if ( m_register.size() <= index ){
            
            throw std::out_of_range( "ECS Register Out Of Range" );
            return nullptr;
        }

        
        // Checks if item is empty
        if ( m_freeSpaces.size() <= 0 ){
            
            return &( m_register[ index ] );
        }

        for ( int j = 0; j < m_freeSpaces.size(); j++ ){
            
            if ( index == m_freeSpaces[j] ){

                return nullptr;
            }
        }
        
        // Not empty
        return &( m_register[ index ] );
        

    };

    /**
     * @brief Gets a pointer to a value using an `index`.
     * 
     * 
     * @param name Name of a value from this register.
     * 
     * @returns 
     * `registerType*` - Pointer to a value.  
     * 
     * `nullptr` - Value not found.
     */    
    registerType* getValue( std::string& name ){

        // No items in register
        if ( m_register.size() <= 0 ){
            
            throw std::out_of_range("ECS Register Out Of Range");
            return nullptr;
        }


        for ( int i = 0; i < m_register.size(); i++ ){

            // Checks if item is empty
            if ( m_freeSpaces.size() > 0 ){
                
                for ( int j = 0; j < m_freeSpaces.size(); j++ ){
                    
                    if ( i == m_freeSpaces[j] ){

                        return nullptr;
                    }
                }
            }

            // Checks if name matches
            if ( m_register[i].getName() == name ){

                return &( m_register[i] );
            }
        }

        std::cerr << "ERROR: Name: `" << name  << "` not found for any value in the register of type" << "registerType" << "\n";
        throw std::out_of_range("ECS Register Name Not Found");
        return nullptr;

    };


    /**
     * @brief Gets a pointer to the register's entire register vector.
     * 
     * 
     * @returns 
     * `std::vector<registerType>*` - Pointer to a vector of type `registerType`.
     * 
     * `nullptr` - Register is empty.
     */
    std::vector< registerType >* getRegister(){

        // Vector is empty
        if ( m_register.size() <= 0 ){
            return nullptr;
        }

        return &m_register;
    }


    /**
     * @brief Gets a pointer to the register's free spaces vector.
     * 
     * 
     * @returns 
     * `std::vector<unsigned int>*` - Pointer to  of type `unsigned int`.
     * 
     * `nullptr` - Vector is empty.
     */
    std::vector< unsigned int >* getFreeSpaces(){

        // Vector is empty
        if ( m_freeSpaces.size() <= 0 ){
            return nullptr;
        }

        return &m_freeSpaces;
    }


    /**
     * @brief Gets the total number of elements, that are not null elements, in the register.
     * 
     * @attention 
     * Calculates the number of ACTIVE elements, excluding those set to be deleted. 
     * 
     * Use `getCount()` for the total size of the register.
     * 
     * 
     * @returns `int` - Number of active elements in a register.
     */
    int getSize(){

        return m_register.size() - m_freeSpaces.size();
    }

    /**
     * @brief Gets the number of elements in the register.
     * 
     * @returns `int` - Number of elements in a register.
     */
    int getCount(){

        return m_register.size();
    }


    // Setter

    /**
     * @brief Adds a new `value` into an `ecsRegisterPtr`.
     * 
     * 
     * @param value Value to add into this register.
     * 
     * @returns `unsigned int` - Index of the added `value` in the `ecsRegisterPtr` ( last index ).
     */
    unsigned int addValue( registerType value ){

        // No free spaces
        if ( m_freeSpaces.size() <= 0 ){
                
            m_register.push_back( value );
            return m_register.size() - 1;
        }

        // Doesn't really matter that we go backwards and don't take the first value
        unsigned int index = m_freeSpaces.back();
        m_freeSpaces.pop_back();

        m_register[ index ] = value;
        return index;
    }

        
    /**
     * @brief Gets a value from `ecsRegisterPtr` using an `index`.
     * 
     * @param index Index of a value to remove from this register.
     */    
    void removeValue( unsigned int index ){

        // Index out of range
        if ( m_register.size() <= index ){
            
            throw std::out_of_range("ECS Register Out Of Range");
            return;
        }

        m_register[ index ] = registerType();
        m_freeSpaces.push_back( index );

    };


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
    
    //----//

    std::array< BaseRegister*, 3 > m_entityPtrs = {    /**< Array of entity register pointers, indexed by there type. */

        &m_entity_base,
        &m_entity_camera,
        &m_entity_empty
    };


    std::array< BaseRegister*, 7 > m_componentPtrs = {    /**< Array of component register pointers, indexed by there type. */
        
        &m_component_base,
        &m_component_blinnPhongMaterial,
        &m_component_material,
        &m_component_mesh,
        &m_component_shader,
        &m_component_texture,
        &m_component_transform3D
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
     * @brief Gets a pointer to a value of `type` using an `index`.
     * 
     * 
     * @tparam registerType Type of the entity to retrieve.
     * @param type Type of the entity register.
     * @param index Index of the entity in the list.
     * 
     * @returns 
     * `registerType*` - Pointer to an entity of type `type` with the specified `index`. 
     * 
     * `nullptr` - Value with specified `index` is currently empty.
     * 
     * Example:
     *  
     * Entity* myEntityPtr = getEntity( ENTITY, 50 );
     */
    template < typename registerType >
    registerType* getEntity( unsigned int& index ){

        // Gets the enum's type, and casts the underlying uint32 to an int
        int typeNum = static_cast< int >( EntityTypeToEnum< registerType >::value );
        
        return static_cast< Register<registerType*> >( m_entityPtrs[ typeNum ] )->getValue( index );
    };

    /**
     * @brief Gets a pointer to a value of `type` using a `name`.
     * 
     * 
     * @attention It is recommended to get the entity by it's index, rather than by name, since this is slower.
     * 
     * @tparam registerType Type of the entity to retrieve.
     * @param type Type of the entity register.
     * @param name Name of the entity in the list.
     * 
     * @returns 
     * `registerType*` - Pointer to an entity of type `type` with the specified `name`. 
     * 
     * `nullptr` - Value with specified `name` is currently empty.
     * 
     * Example:
     *  
     * Entity* myEntityPtr = getEntity( ENTITY, "entity_name" );
     */
    template < typename registerType >
    registerType* getEntity( std::string& name ){

        // Gets the enum's type, and casts the underlying uint32 to an int
        int typeNum = static_cast< int >( EntityTypeToEnum< registerType >::value );
        
        return static_cast< Register<registerType*> >( m_entityPtrs[ typeNum ] )->getValue( name );
    };

    /**
     * @brief Gets a list of pointers to every entity of type `registerType`.
     * 
     * 
     * @tparam registerType Type of the component to retrieve.
     * 
     * @returns
     * `std::vector< registerType* >` - List of pointers to every component of type `registerType`.
     */
    template < typename registerType >
    std::vector< registerType* > getEveryEntity(){

        std::vector< registerType* > ptrList = std::vector< registerType* >();

        // Gets the enum's type and casts the underlying uint32 to an int
        int typeNum = static_cast< int >(  EntityTypeToEnum< registerType >::value );
        Register< registerType* > registerObj = static_cast< Register<registerType*> >( m_componentPtrs[ typeNum ] );
        
        // Register is empty
        if ( registerObj.getCount() <= 0 ){
            
            return ptrList;
        }
        

        // Loops over each component, only adding values that are not marked for deletion

        registerType* valuePtr;

        for ( int i = 0; i < registerObj.getCount(); i++ ){
            
            valuePtr = registerObj.getValue( i );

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
        int typeNum = static_cast< int >( ComponentTypeToEnum< registerType >::value );
        
        return static_cast< Register<registerType*> >( m_componentPtrs[ typeNum ] )->getValue( index );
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
        int typeNum = static_cast< int >( ComponentTypeToEnum< registerType >::value );
        
        return static_cast< Register<registerType*> >( m_componentPtrs[ typeNum ] )->getValue( name );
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

        // Gets the enum's type and casts the underlying uint32 to an int
        int typeNum = static_cast< int >(  ComponentTypeToEnum< registerType >::value );
        Register< registerType* > registerObj = static_cast< Register<registerType*> >( m_componentPtrs[ typeNum ] );
        
        // Register is empty
        if ( registerObj.getCount() <= 0 ){
            
            return ptrList;
        }
        

        // Loops over each component, only adding values that are not marked for deletion

        registerType* valuePtr;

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

        // Gets the enum's type, and casts the underlying uint32 to an int
        int typeNum = static_cast< int >( EntityTypeToEnum< registerType >::value );

        return static_cast< Register<registerType*> >( m_entityPtrs[ typeNum ] )->addValue( value );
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
        int typeNum = static_cast< int >( ComponentTypeToEnum< registerType >::value );

        return static_cast< Register<registerType*> >( m_componentPtrs[ typeNum ] )->addValue( value );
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

        // Gets the enum's type, and casts the underlying uint32 to an int
        int typeNum = static_cast< int >( EntityTypeToEnum< registerType >::value );

        static_cast< Register<registerType*> >( m_entityPtrs[ typeNum ] )->removeValue( index );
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
        int typeNum = static_cast< int >( ComponentTypeToEnum< registerType >::value );

        static_cast< Register<registerType*> >( m_componentPtrs[ typeNum ] )->removeValue( index );
    };

};