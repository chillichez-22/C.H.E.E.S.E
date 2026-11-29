#include "components/transform.hpp"


// Constructor

Transform3D::Transform3D(

    std::string name,
    unsigned int index,
    Vector3 pos,
    Vector3 rotation,
    Vector3 scale
    
): Component(
    name,
    index
){

    m_position[0] = std::float64_t( pos.x );
    m_position[1] = std::float64_t( pos.y );
    m_position[2] = std::float64_t( pos.z );

    m_rotation[0] = std::float64_t( rotation.x );
    m_rotation[1] = std::float64_t( rotation.y );
    m_rotation[2] = std::float64_t( rotation.z );

    m_scale[0] = std::float32_t( scale.x );
    m_scale[1] = std::float32_t( scale.y );
    m_scale[2] = std::float32_t( scale.z );

};




/* Getters */

// Position

Vector3 Transform3D::getPos() const{

    return Vector3(  
        float( m_position[0] ),
        float( m_position[1] ),
        float( m_position[2] )
    );
};

float Transform3D::getPosX() const{

    return float( m_position[0] ); 
};

float Transform3D::getPosY() const{

    return float( m_position[1] );
};

float Transform3D::getPosZ() const{

    return float( m_position[2] ); 
};


// Rotation

Vector3 Transform3D::getRotation() const{

    return Vector3(  
        float( m_rotation[0] ),
        float( m_rotation[1] ),
        float( m_rotation[2] )
    );
};

float Transform3D::getRotationX() const{

    return float( m_rotation[0] ); 
};

float Transform3D::getRotationY() const{

    return float( m_rotation[1] ); 
};

float Transform3D::getRotationZ() const{

    return float( m_rotation[2] ); 
};


// Scale

Vector3 Transform3D::getScale() const{

    return Vector3(  
        float( m_scale[0] ),
        float( m_scale[1] ),
        float( m_scale[2] )
    );
};

float Transform3D::getScaleX() const{

    return float( m_scale[0] ); 
};

float Transform3D::getScaleY() const{

    return float( m_scale[1] ); 
};

float Transform3D::getScaleZ() const{

    return float( m_scale[2] ); 
};



/* Setters */


// Position

/**
 * Setter for the position's x,y,z values using a `Vector3`.
 * 
 * @param positionVector Vector to set the position.
 */
void Transform3D::setPos( Vector3 positionVector){

    m_position[0] = std::float64_t( positionVector.x );
    m_position[1] = std::float64_t( positionVector.y );
    m_position[2] = std::float64_t( positionVector.z );
};

/**
 * @brief Setter for the position's x value.
 * 
 * @param x X value to set.
 */
void Transform3D::setPosX( float x ){

    m_position[0] = std::float64_t( x );
};

/**
 * @brief Setter for the position's y value.
 * 
 * @param y Y value to set.
 */
void Transform3D::setPosY( float y ){

    m_position[1] = std::float64_t( y );
};

/**
 * @brief Setter for the position's z value.
 * 
 * @param z Z value to set.
 */
void Transform3D::setPosZ( float z ){

    m_position[2] = std::float64_t( z );
};


// Rotate

/**
 * Setter for the rotation's x,y,z values using a `Vector3`.
 * 
 * @param rotationVector Vector to set the rotation.
 */
void Transform3D::setRotate( Vector3 rotationVector){

    m_rotation[0] = std::float64_t( rotationVector.x );
    m_rotation[1] = std::float64_t( rotationVector.y );
    m_rotation[2] = std::float64_t( rotationVector.z );
};

/**
 * @brief Setter for the rotation's x value.
 * 
 * @param x X value, in degrees, to set.
 */
void Transform3D::setRotateX( float degrees ){

    m_rotation[0] = std::float64_t( degrees );
};

/**
 * @brief Setter for the rotation's y value.
 * 
 * @param y Y value, in degrees, to set.
 */
void Transform3D::setRotateY( float degrees ){

    m_rotation[1] = std::float64_t( degrees );
};

/**
 * @brief Setter for the rotation's z value.
 * 
 * @param z Z value, in degrees, to set.
 */
void Transform3D::setRotateZ( float degrees ){

    m_rotation[2] = std::float64_t( degrees );
};


// Scale

/**
 * Setter for the scale's x,y,z values using a `Vector3`.
 * 
 * @param scaleVector Vector to set the scale.
 */
void Transform3D::setScale( Vector3 scaleVector){

    m_scale[0] = std::float32_t( scaleVector.x );
    m_scale[1] = std::float32_t( scaleVector.y );
    m_scale[2] = std::float32_t( scaleVector.z );
};

/**
 * @brief Setter for the scale's x value.
 * 
 * @param x X scale to set.
 */
void Transform3D::setScaleX( float x ){

    m_scale[0] = std::float32_t( x );
};

/**
 * @brief Setter for the scale's y value.
 * 
 * @param y Y scale to set.
 */
void Transform3D::setScaleY( float y ){

    m_scale[1] = std::float32_t( y );
};

/**
 * @brief Setter for the scale's z value.
 * 
 * @param z Z scale to set.
 */
void Transform3D::setScaleZ( float z ){

    m_scale[2] = std::float32_t( z );
};

