#pragma once

#include <cmath>
#include <iostream>


// Forward declarations
struct Vector3;
struct Vector4;


/**
 * @brief A vector of floats with 2 components: x, y.
 * 
 */
struct Vector2{

    float x;
    float y;


    /**
     * @brief Constructor for a new Vector2.
     * 
     * @param fillVal Value to fill the vector with.
     */
    Vector2( float fillValue = 0.0 );

    /**
     * @brief Constructor for a new Vector2.
     * 
     * @param xVal Float for the x component.
     * @param yVal Float for the y component.
     */
    Vector2( 
        float xVal, 
        float yVal 
    );


    // Conversion

    /**
     * @brief Constructor for a new Vector2
     * 
     * @param vector Vector to convert.
     */
    Vector2( Vector3 vector );

    /**
     * @brief Constructor for a new Vector2
     * 
     * @param vector Vector to convert.
     */
    Vector2( Vector4 vector );



    //Iostream

    /**
     * @brief Allows the use of `<iostream>` to print this object.
     * 
     * @param os Output stream object.
     * @param obj Object to output into stream.
     * 
     * @returns `ostream` Output stream object. 
     */
    friend std::ostream& operator<<( std::ostream& os, const Vector2 obj ){
        os << "{" << obj.x << "," << obj.y << "}";
        return os;
    }

    // Comparison Operator Overloading

    /**
     * @brief Returns the comparison of this + another `Vector2`.
     * 
     * @param vector Other vector to compare.
     * 
     * @return `bool` - Comparison of the two vectors.
     */
    bool operator==( Vector2& vector );

    /**
     * @brief Returns the not comparison of this + another `Vector2`.
     * 
     * @param vector Other vector to compare.
     * 
     * @return `bool` - Comparison of the two vectors.
     */
    bool operator!=( Vector2& vector );


    // Basic Operator Overloading

    /**
     * @brief Returns the addition of this + another `Vector2`.
     * 
     * @param vector Other vector to add.
     * 
     * @returns `Vector2` - Addition of the two vectors.
     */
    Vector2 operator+( Vector2& vector );

    /**
     * @brief Returns the subtraction of this - another `Vector2`.
     * 
     * @param vector Other vector to sub.
     * 
     * @returns `Vector2` - Subtraction of the two vectors.
     */
    Vector2 operator-( Vector2& vector );

    /**
     * @brief Returns the multiplication of this - another `Vector2`.
     * 
     * @param vector Other vector to multiply.
     * 
     * @returns `Vector2` - Multiplication of the two vectors.
     */
    Vector2 operator*( Vector2& vector );

    /**
     * @brief Returns the division of this - another `Vector2`.
     * 
     * @param vector Other vector to divide.
     * 
     * @returns `Vector2` - Division of the two vectors.
     */
    Vector2 operator/( Vector2& vector );

    /**
     * @brief Returns the vector raised to the power of `scale`.
     * 
     * @param vector Other vector to add.
     * 
     * @returns `Vector2` - Vector raised by the `scale`.
     */
    Vector2 operator^( float& scale );


    // Assignment Operator Overloading

    /**
     * @brief Returns the addition of this + another `Vector2`.
     * 
     * @param vector Other vector to add.
     */
    void operator+=( Vector2& vector );

    /**
     * @brief Returns the subtraction of this - another `Vector2`.
     * 
     * @param vector Other vector to sub.
     */
    void operator-=( Vector2& vector );

    /**
     * @brief Returns the multiplication of this - another `Vector2`.
     * 
     * @param vector Other vector to multiply.
     */
    void operator*=( Vector2& vector );

    /**
     * @brief Returns the division of this - another `Vector2`.
     * 
     * @param vector Other vector to divide.
     */
    void operator/=( Vector2& vector );

    /**
     * @brief Returns the vector raised to the power of `scale`.
     * 
     * @param vector Other vector to add.
     */
    void operator^=( float& scale );


    // Vector Maths

    /**
     * @brief Returns the gradient of this Vector2.
     * 
     * @returns `float` - Gradient of the Vector2.
    */
    float gradient();

    /**
     * @brief Returns the magnitude of this Vector2.
     * 
     * @returns `float` - Magnitude of the Vector2.
     */
    float magnitude();

    /**
     * @brief Normalises this vector to a unit vector.
     */
    void normalise();

    /**
     * @brief Returns the unit vector of this Vector2.
     *
     * @return `Vector2` - Unit vector for this vector.
     */
    Vector2 normalised();

    /**
     * @brief Scales this Vector2 by the inputted factor.
     * 
     * @attention 
     * This does NOT scale the vector TO the inputted factor, it simply multiplies the vector BY the scale. 
     * `scaleTo()` scales the vector to the inputted factor.
     * 
     * @param factor Factor to scale the Vector2.
     */
    void scale( float factor );

    /**
     * @brief Scales this Vector2 scaled to the inputted factor.
     * 
     * @attention This scales the vector TO the inputted factor.
     *            scale( ) scales the vector by the inputted factor.
     * 
     * @param factor Length to set the Vector2's magnitude.
     */
    void scaleTo( float factor );

    /**
     * @brief Returns this Vector2 scaled by the inputted factor.
     * 
     * @attention This does NOT scale the vector TO the inputted factor, it simply
     *            multiplies the vector BY the scale. scaleTo( ) scales the vector 
     *            to the inputted factor.
     * 
     * @param factor Factor to scale the Vector2.
     * 
     * @return `Vector2` - Vector scaled by the factor.
     */
    Vector2 scaled( float factor );

    /**
     * @brief Returns this Vector2 scaled to the inputted factor.
     * 
     * @attention This scales the vector TO the inputted factor.
     *            scale( ) scales the vector by the inputted factor.
     * 
     * @param factor Length to set the Vector2's magnitude.
     * 
     * @return `Vector2` - Vector scaled to the factor.
     */
    Vector2 scaledTo( float factor );


    // Vector Rotations

    /**
     * @brief Returns the angle of this Vector2 in degrees.
     * 
     * @attention The `cmath` library uses radians natively for all angles and
     *            functions; are you sure your using the correct method? 
     *            `angleRadians( )` returns the radian angle.
     * 
     * @returns `float` - Vector2's inner angle in degrees.
     */
    float angleDegrees();

    /**
     * @brief Returns the angle of this Vector2 in radians.
     * 
     * @returns `float` - Vector2's inner angle in radians.
     */
    float angleRadians();

};


/**
 * @brief Returns the dot product of the inputted Vector2s.
 * 
 * @param vectorOne First vector.
 * @param vectorTwo Second vector.
 * 
 * @returns `float` - Dot product of the Vector2s.
 */
float dot( Vector2& vectorOne, Vector2& vectorTwo );
