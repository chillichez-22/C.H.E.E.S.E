#pragma once

#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <glad/glad.h>

#include "components/base_component.hpp"
#include "maths/vector_2.hpp"
#include "maths/vector_3.hpp"
#include "maths/vector_4.hpp"
#include "maths/matrix.hpp"


/**
 * @brief Shader component specifying how a `Mesh` should be drawn using a `Material`.
 * 
 * @details
 * Compiles and links shader code form files, passes file locations as constructor parameters,
 * and a bunch of setters for uniforms.
 * 
 */
class Shader: public Component{

private:

	unsigned int m_id; /*< Unique identifier for the shader. */

private:

	/**
	 * @brief Checks for any errors when creating a new shader
	 * 
	 * @param shader ID for the shader.
	 * @param type Type of shader.
	 */
	void checkCompileErrors( 
		GLuint shader, 
		std::string type 
	);


public:

	// Constructors

	/**
	 * @brief default constructor for a shader.
	 */
	Shader(){};

	/**
	 * @brief Constructor for a new shader.
	 * 
	 * @param name Name of the shader.
     * @param index Index of the component, in it's component list.
	 * @param vertexPath Pointer to the path for the vertex shader.
	 * @param fragmentPath Pointer to the path for the fragment shader.
	 */
	Shader(
		std::string name,
    	unsigned int index,
		const char* vertexPath, 
		const char* fragmentPath
	);

	/**
	 * @brief Constructor for a new shader.
	 * 
	 * @param vertexPath Pointer to the path for the vertex shader.
	 * @param fragmentPath Pointer to the path for the fragment shader.
	 */
	Shader(
		std::string name,
    	unsigned int index,
		std::string vertexPath, 
		std::string fragmentPath
	);


	// Initialisation

	/**
	 * @brief Uses the shader.
	 */
	void use();

	    
    // Component Functionality
    
    /**
     * @brief Runs only once, when this component is first initialised.
     * 
     * @details 
     * We dont pass in a index for the entity as we would have to find it in the registry again.
     * And that is a waste of time, considering we already have it. Since we used it to find this
     * component. 
     * 
     * @param entity Reference to the pointer of the entity, that uses this component.
     */
    void awake( Entity*& entity ) override;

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
    void start( Entity*& entity ) override;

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
    void update( Entity*& entity ) override;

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
    void end( Entity*& entity ) override;


	// Getters

	/**
	 * @brief Getter for the Shader's ID
	 * 
	 * @return `uint` - ID for the shader.
	 */
	inline unsigned int getID() const { return m_id; }


	// Utility uniform functions

	/**
	 * @brief Sets a bool.
	 * 
	 * @param name Variable identifier.
	 * @param value Variable value.
	 */
	void setBool(
		const std::string& name, 
		bool value
	) const;

	/**
	 * @brief Sets an int.
	 * 
	 * @param name Variable identifier.
	 * @param value Variable value.
	 */
	void setInt(
		const std::string& name, 
		int value
	) const;

	/**
	 * @brief Sets a float.
	 * 
	 * @param name Variable identifier.
	 * @param value Variable value.
	 */
	void setFloat(
		const std::string& name, 
		float value
	) const;

	/**
	 * @brief Sets a vector 2.
	 * 
	 * @param name Variable identifier.
	 * @param value Variable value.
	 */
	void setVec2(
		const std::string& name, 
		const Vector2& value
	) const;

	/**
	 * @brief Sets a vector 2.
	 * 
	 * @param name Variable identifier.
	 * @param x X component.
	 * @param y Y component.
	 */
	void setVec2(
		const std::string& name, 
		float x, 
		float y
	) const;

	/**
	 * @brief Sets a vector 3.
	 * 
	 * @param name Variable identifier.
	 * @param value Variable value.
	 */
	void setVec3(
		const std::string& name, 
		const Vector3& value
	) const;
	
	/**
	 * @brief Sets a vector 3.
	 * 
	 * @param name Variable identifier.
	 * @param x X component.
	 * @param y Y component.
	 * @param z Z component.
	 */
	void setVec3(
		const std::string& name, 
		float x, 
		float y, 
		float z
	) const;

	/**
	 * @brief Sets a vector 4.
	 * 
	 * @param name Variable identifier.
	 * @param value Variable value.
	 */
	void setVec4(
		const std::string& name, 
		const Vector4& value
	) const;

	/**
	 * @brief Sets a vector 4.
	 * 
	 * @param name Variable identifier.
	 * @param x X component.
	 * @param y Y component.
	 * @param z Z component.
	 * @param w W component.
	 */
	void setVec4(
		const std::string& name, 
		float x, 
		float y, 
		float z, 
		float w
	);

	/**
	 * @brief Sets a matrix 2x2.
	 * 
	 * @param name Variable identifier.
	 * @param mat Matrix value.
	 */
	void setMat2(
		const std::string& name, 
		const Matrix<float, 2, 2>& mat
	) const;

	/**
	 * @brief Sets a matrix 3x3.
	 * 
	 * @param name Variable identifier.
	 * @param mat Matrix value.
	 */
	void setMat3(
		const std::string& name, 
		const Matrix3x3<float>& mat
	) const;

	/**
	 * @brief Sets a matrix 4x4.
	 * 
	 * @param name Variable identifier.
	 * @param mat Matrix value. 
	 */
	void setMat4(
		const std::string& name, 
		const Matrix4x4<float>& mat
	) const;

	/**
	 * @brief Sets a uniform block.
	 * 
	 * @param name Variable identifier.
	 * @param uniformBlock Uniform block value.
	 */
	void setUniformBlock(
		const std::string& name, 
		unsigned int uniformBlock
	) const;

};
#endif

