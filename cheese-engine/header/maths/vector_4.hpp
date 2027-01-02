#pragma once

#include <cmath>
#include <iostream>

#include "maths/math_utils.hpp"

// Forward declaration
struct Vector2;
struct Vector3;


/**
 * @brief A vector of floats with 4 components: x, y, z, w.
 */
struct Vector4{

    float x;
    float y;
    float z;
    float w;

public:

    // Constructors

    /**
     * @brief Constructor for a new Vector4.
     * 
     * @param fillVal Value to fill the vector with.
     */
    Vector4( float fillVal = 0.f );

    /**
     * @brief Constructor for a new Vector4.
     * 
     * @param xVal Float for the x component.
     * @param yVal Float for the y component.
     * @param zVal Float for the z component.
     * @param wVal Float for the w component.
     */
    Vector4( 
        float xVal,
        float yVal, 
        float zVal, 
        float wVal 
    );


    // Conversions

    /**
     * @brief Constructor for a new Vector4.
     * 
     * @param vector Vector to copy from.
     * @param zVal Float for the z component.
     * @param wVal Float for the w component.
     */
    Vector4( 
        Vector2 vector, 
        float zVal = 0.f, 
        float wVal = 0.f 
    );

    /**
     * @brief Constructor for a new Vector4.
     * 
     * @param vector Vector to copy from.
     * @param wVal Float for the w component.
     */
    Vector4( 
        Vector3 vector, 
        float wVal = 0.0f 
    );

    
    // Iostream

    /**
     * @brief Allows the use of `<iostream>` to print this object.
     * 
     * @param os Output stream object.
     * @param obj Object to output into stream.
     * 
     * @returns `ostream` - Output stream object. 
     */
    friend std::ostream& operator<<( std::ostream& os, const Vector4 obj ){

        os << "{" << obj.x << "," << obj.y << "," << obj.z << "," << obj.w << "}";
        
        return os;
    }
};


// Vector Basic

/**
 * @brief Returns the addition of vectorOne + vectorTwo.
 * 
 * @param vectorOne First vector to add.
 * @param vectorTwo Second vector to add.
 * 
 * @returns `Vector4` - New Vector4 of the added Vector4s.
 */
Vector4 add( Vector4& vectorOne, Vector4& vectorTwo );

/**
 * @brief Returns the subtraction of vectorTwo - vectorOne. 
 * 
 * @param vectorOne First vector to subtract.
 * @param vectorTwo Second vector to subtract.
 * 
 * @returns `Vector4` - New Vector4 of the subtracted Vector4s.
 */
Vector4 sub( Vector4& vectorOne, Vector4& vectorTwo );

/**
 * @brief Returns the multiplication of vectorOne * vectorTwo. 
 * 
 * @param vectorOne First vector to multiply.
 * @param vectorTwo Second vector to multiply.
 * 
 * @returns `Vector4` - New Vector4 of the divided Vector4s.
 */
Vector4 multiply( Vector4& vectorOne, Vector4& vectorTwo );

/**
 * @brief Returns the division of vectorTwo / vectorOne. 
 * 
 * @param vectorOne First vector to divide.
 * @param vectorTwo Second vector to divide.
 * 
 * @returns `Vector4` - New Vector4 of the divided Vector4s.
 */
Vector4 divide( Vector4& vectorOne, Vector4& vectorTwo );


// Vector math

/**
 * @brief Returns the magnitude of the inputted Vector4s.
 * 
 * @param vector Vector to find the magnitude.
 * 
 * @returns `float` - Float of the magnitude of the Vector4s.
 */
float magnitude( Vector4& vector );

/**
 * @brief Returns the inputted Vector4 scaled by the inputted factor.
 * 
 * @attention This does NOT scale the vector TO the inputted factor, it simply
 *            multiplies the vector BY the scale. scaleTo( ) scales the vector to 
 *            the inputted factor.
 * 
 * @param vector Vector to be scaled.
 * @param factor Factor to scale the Vector4.
 * 
 * @returns `Vector4` - Vector4 of the vector scaled.
 */
Vector4 scale( Vector4& vector, float factor );

/**
 * @brief Returns the inputted Vector4 scaled to the inputted factor.
 * 
 * @attention This scale the vector TO the inputted factor. 
 *            scale( ) scales the vector by the inputted factor.
 * 
 * @param vector Vector to be scaled.
 * @param factor Length to set the Vector4's magnitude.
 * 
 * @returns `Vector4` - Vector4 of the vector scaled to the factor.
 */
Vector4 scaleTo( Vector4& vector, float factor );

/**
 * @brief Returns the unit vector of the inputted Vector4.
 * 
 * @param vector Vector to calculate the unit vector.
 * 
 * @returns `Vector4` - Vector4 for the unit vector.
 */
Vector4 unit( Vector4& vector );

/**
 * @brief Returns the dot product of the inputted Vector4s.
 * 
 * @param vectorOne First vector.
 * @param vectorTwo Second vector.
 * 
 * @returns `float` - Float of the dot product of the Vector4s.
 */
float dot( Vector4& vectorOne, Vector4& vectorTwo );
