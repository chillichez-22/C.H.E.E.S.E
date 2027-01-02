#pragma once

#include <iostream>
#include <vector>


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

