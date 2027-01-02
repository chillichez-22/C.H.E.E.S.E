#pragma once

#include <cmath>
#include <iostream>

#include "maths/math_utils.hpp"

// Forward declarations
struct Vector2;
struct Vector4;


/**
 * @brief A vector of floats with 3 components: x, y, z.
 */
struct Vector3{

    float x;
    float y;
    float z;

public:

    // Constructors

    /**
     * @brief Constructor for a new Vector3
     * 
     * @param fillVal Value to fill the vector with.
     */
    Vector3( float fillValue = 0.0 );

    /**
     * @brief Constructor for a new Vector3
     * 
     * @param xVal Float for the x component
     * @param yVal Float for the y component
     * @param zVal Float for the z component
     * 
     * @returns `Vector3` - `Vector3` -  new Vector3
     */
    Vector3( 
        float xVal, 
        float yVal, 
        float zVal
    );


    // Conversions

    /**
     * @brief Constructor for a new Vector3
     * 
     * @param vector Vector to convert.
     * @param zVal Z value to set.
     */
    Vector3( 
        Vector2 vector, 
        float zVal = 0.f 
    );

    /**
     * @brief Constructor for a new Vector3
     * 
     * @param vector Vector to convert.
     */
    Vector3( Vector4 vector );


    
    //Iostream

    /**
     * @brief Allows the use of `<iostream>` to print this object.
     * 
     * @param os Output stream object.
     * @param obj Object to output into stream.
     * 
     * @returns `ostream` - Output stream object. 
     */
    friend std::ostream& operator<<( std::ostream& os, const Vector3 obj ){

        os << "{" << obj.x << "," << obj.y << "," << obj.z << "}";
        
        return os;
    }
    
    // Comparison Operator Overloading

    /**
     * @brief Returns the comparison of this + another `Vector3`.
     * 
     * @param vector Other vector to compare.
     * 
     * @returns `bool` - Comparison of the two vectors.
     */
    bool operator==( Vector3& vector );

    /**
     * @brief Returns the inverse comparison of this + another `Vector3`.
     * 
     * @param vector Other vector to compare.
     * 
     * @returns `bool` - Comparison of the two vectors.
     */
    bool operator!=( Vector3& vector );


    // Basic Operator Overloading

    /**
     * @brief Returns the addition of this + another `Vector3`.
     * 
     * @param vector Other vector to add.
     * 
     * @returns `Vector3` - Addition of the two vectors.
     */
    Vector3 operator+( Vector3& vector );

    /**
     * @brief Returns the subtraction of this - another `Vector3`.
     * 
     * @param vector Other vector to sub.
     * 
     * @returns `Vector3` - Subtraction of the two vectors.
     */
    Vector3 operator-( Vector3& vector );

    /**
     * @brief Returns the multiplication of this - another `Vector3`.
     * 
     * @param vector Other vector to multiply.
     * 
     * @returns `Vector3` - Multiplication of the two vectors.
     */
    Vector3 operator*( Vector3& vector );

    /**
     * @brief Returns the division of this - another `Vector3`.
     * 
     * @param vector Other vector to divide.
     * 
     * @returns `Vector3` - Division of the two vectors.
     */
    Vector3 operator/( Vector3& vector );

    /**
     * @brief Returns the vector raised to the power of `scale`.
     * 
     * @param vector Other vector to add.
     * 
     * @returns `Vector3` - Vector raised by the `scale`.
     */
    Vector3 operator^( float& scale );


    // Assignment Operator Overloading

    /**
     * @brief Returns the addition of this + another `Vector3`.
     * 
     * @param vector Other vector to add.
     */
    void operator+=( Vector3& vector );

    /**
     * @brief Returns the subtraction of this - another `Vector3`.
     * 
     * @param vector Other vector to sub.
     */
    void operator-=( Vector3& vector );

    /**
     * @brief Returns the multiplication of this - another `Vector3`.
     * 
     * @param vector Other vector to multiply.
     */
    void operator*=( Vector3& vector );

    /**
     * @brief Returns the division of this - another `Vector3`.
     * 
     * @param vector Other vector to divide.
     */
    void operator/=( Vector3& vector );

    /**
     * @brief Returns the vector raised to the power of `scale`.
     * 
     * @param vector Other vector to add.
     */
    void operator^=( float& scale );



    // Vector Basic

    /**
     * @brief Returns the addition of vectorOne + vectorTwo.
     *
     * @param otherVector Second vector to add.
     * 
     * @returns `Vector3` - New Vector3 of the added Vector3s.
     */
    Vector3 add( Vector3& otherVector );

    /**
     * @brief Returns the subtraction of vectorTwo - vectorOne.
     *
     * @param otherVector Second vector to subtract.
     * 
     * @returns `Vector3` - New Vector3 of the subtracted Vector3s.
     */
    Vector3 sub( Vector3& otherVector );

    /**
     * @brief Returns the multiplication of vectorOne * vectorTwo. 
     *
     * @param otherVector Second vector to multiply.
     * 
     * @returns `Vector3` - New Vector3 of the divided Vector3s.
     */
    Vector3 multiply( Vector3& otherVector );

    /**
     * @brief Returns the division of vectorTwo / vectorOne. 
     *
     * @param otherVector Second vector to divide.
     * 
     * @returns `Vector3` - New Vector3 of the divided Vector3s.
     */
    Vector3 divide( Vector3& otherVector );


    // Vector math

    /**
     * @brief Returns the magnitude of the inputted Vector3s.
     * 
     * @returns `float` - Float of the magnitude of the Vector3s.
     */
    float magnitude();

    /**
     * @brief Returns the inputted Vector3 scaled by the inputted factor.
     * 
     * @attention This does NOT scale the vector TO the inputted factor, it simply
     *            multiplies the vector BY the scale. scaleTo( ) scales the vector to 
     *            the inputted factor.
     * 
     * @param factor Factor to scale the Vector3.
     * 
     * @returns `Vector3` - Vector3 of the vector scaled.
     */
    Vector3 scale( float factor );

    /**
     * @brief Returns the inputted Vector3 scaled to the inputted factor.
     * 
     * @attention This scale the vector TO the inputted factor. 
     *            scale( ) scales the vector by the inputted factor.
     * 
     * @param factor Length to set the Vector3's magnitude.
     * 
     * @returns `Vector3` - Vector3 of the vector scaled to the factor.
     */
    Vector3 scaleTo( float factor );

    /**
     * @brief Returns the unit vector of the inputted Vector3.
     * 
     * @param vector Vector to calculate the unit vector.
     * 
     * @returns `Vector3` - Vector3 for the unit vector.
     */
    Vector3 unit();


    // Vector Rotations

    /**
     * @brief Returns the 3 inner angles of the inputted Vector3 in degrees.
     * 
     * @attention The `cmath` library uses radians natively for all angles and
     *            functions; are you sure your using the correct method ? 
     *            angleRadians( ) returns the radian angle.
     * 
     * @returns `Vector3` - Vector3 representing the Vector3's 3 inner angles in degrees.
     */
    Vector3 angleDegrees();

    /**
     * @brief Returns the 3 inner angles of the inputted Vector3 in radians.
     * 
     * @returns `Vector3` - Vector3 representing the Vector3's 3 inner angles in radians.
     */
    Vector3 angleRadians();
};

/**
 * @brief Returns the dot product of the inputted Vector3s.
 * 
 * @param vectorOne First vector.
 * @param vectorTwo Second vector.
 * 
 * @returns `float` - Float of the dot product of the vectors.
 */
float dot( Vector3& vectorOne, Vector3& vectorTwo );


/**
 * @brief Returns the cross product of the inputted Vector3s.
 * 
 * @param vectorOne First vector.
 * @param vectorTwo Second vector.
 * 
 * @returns `Vector3` - Vector3 of the cross product of the Vector3s.
 */
Vector3 cross( Vector3& vectorOne, Vector3& vectorTwo );