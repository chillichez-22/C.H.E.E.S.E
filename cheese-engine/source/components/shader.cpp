#include "components/shader.hpp"

#include <fstream>
#include <sstream>
#include <iostream>


// Private

void Shader::checkCompileErrors(
    GLuint shader, 
    std::string type
){
	GLint success;
	GLchar infoLog[1024];
	
	if (type != "PROGRAM"){
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success){
			glGetShaderInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n";
		}
	}
	else{
		glGetProgramiv(shader, GL_LINK_STATUS, &success);
		if (!success){
			glGetProgramInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n";
		}
	}
	
}


// Constructors

Shader::Shader(
	std::string name,
    unsigned int index,
    std::string vertexPath, 
    std::string fragmentPath
){
	Shader(
		name,
		index,
		vertexPath.c_str(),
		fragmentPath.c_str()
	);
}

Shader::Shader(
	std::string name,
    unsigned int index,
    const char* vertexPath, 
    const char* fragmentPath
): 
	Component(
		name,
		index
	)
{
	// retrieve the vertex/fragment source code from filePath
	std::string vertexCode;
	std::string fragmentCode;
	std::ifstream vShaderFile;
	std::ifstream fShaderFile;

	// ensure ifstream objects can throw exceptions:
	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

	try{
		// open files
		vShaderFile.open(vertexPath);
		fShaderFile.open(fragmentPath);
		std::stringstream vShaderStream, fShaderStream;
		// read file's buffer contents into streams
		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();
		// close file handlers
		vShaderFile.close();
		fShaderFile.close();
		// convert stream into string
		vertexCode = vShaderStream.str();
		fragmentCode = fShaderStream.str();

	}
	catch (std::ifstream::failure e){
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ" << std::endl;
	}

	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();

	// compile shaders
	unsigned int vertex, fragment;

	// vertex shader
	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vShaderCode, NULL);
	glCompileShader(vertex);
	checkCompileErrors(vertex, "VERTEX");

	// fragment Shader
	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment, 1, &fShaderCode, NULL);
	glCompileShader(fragment);
	checkCompileErrors(fragment, "FRAGMENT");

	// shader Program
	m_id = glCreateProgram();
	glAttachShader(m_id, vertex);
	glAttachShader(m_id, fragment);
	glLinkProgram(m_id);
	checkCompileErrors(m_id, "PROGRAM");

	// delete the shaders as they're linked into our program now and no longer necessary
	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

void Shader::use(){ 
	glUseProgram(m_id); 
}


// Component Functionality

void Shader::awake( Entity*& entity ){
    // Complete
}

void Shader::start( Entity*& entity ){
    // Complete
}

void Shader::update( Entity*& entity ){
    // Complete
}

void Shader::end( Entity*& entity ){
    // Complete
}


// Uniforms setter

void Shader::setBool(
    const std::string& name,
    bool value 
) const{
	glUniform1i(glGetUniformLocation(m_id, name.c_str()), (int)value);
}

void Shader::setInt(
    const std::string& name,
    int value 
) const{
	glUniform1i(glGetUniformLocation(m_id, name.c_str()), value);
}

void Shader::setFloat(
    const std::string& name,
    float value 
) const{
	glUniform1f(glGetUniformLocation(m_id, name.c_str()), value);
}

void Shader::setVec2(
    const std::string& name, 
    const Vector2& value 
) const{
	glUniform2f(glGetUniformLocation(m_id, name.c_str()), value.x, value.y);
}

void Shader::setVec2(
    const std::string& name, 
    float x, float y
) const{
	glUniform2f(glGetUniformLocation(m_id, name.c_str()), x, y);
}

void Shader::setVec3(
    const std::string& name, 
    const Vector3& value 
) const{
	glUniform3f(glGetUniformLocation(m_id, name.c_str()), value.x, value.y, value.z);
}

void Shader::setVec3(
    const std::string& name, 
    float x, 
    float y,
    float z
) const{
	glUniform3f(glGetUniformLocation(m_id, name.c_str()), x, y, z);
}

void Shader::setVec4(
    const std::string& name, 
    const Vector4& value 
) const{
	glUniform4f(glGetUniformLocation(m_id, name.c_str()), value.x, value.y, value.z, value.w);
}

void Shader::setVec4(
    const std::string& name, 
    float x, 
    float y, 
    float z, 
    float w
){
	glUniform4f(glGetUniformLocation(m_id, name.c_str()), x, y, z, w);
}

void Shader::setMat2(
    const std::string& name, 
    const Matrix<float,2,2>& mat 
) const{
	glUniformMatrix2fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, mat.getDataReference() );
}

void Shader::setMat3(
    const std::string& name, 
    const Matrix3x3<float>& mat 
) const{
	glUniformMatrix3fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, mat.getDataReference() );
}

void Shader::setMat4(
    const std::string& name, 
    const Matrix4x4<float>& mat 
) const{
	glUniformMatrix4fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, mat.getDataReference() );
}

void Shader::setUniformBlock(
    const std::string& name, 
    unsigned int uniformBlock
) const{
	unsigned int uniformBlockIndex = glGetUniformBlockIndex(m_id, name.c_str());
	glUniformBlockBinding(m_id, uniformBlockIndex, uniformBlock);
}
