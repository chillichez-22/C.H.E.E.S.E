#pragma once

#include <vector>
#include <glad/glad.h>

#include "components/base_component.hpp"


/**
 * @brief Mesh component for specifying vertex data.
 */
class Mesh : public Component{

private:

    unsigned int m_vbo = 0;     /*< Opengl buffer id for the vbo. */
    unsigned int m_vao = 0;     /*< Opengl buffer id for the vao. */
    unsigned int m_ebo = 0;     /*< Opengl buffer id for the ebo. */

    unsigned int m_vertexCount = 0;     /*< Number of vertexes in the vbo*/

    GLenum m_renderMode = GL_TRIANGLES; /*< Mode to render the mesh. */


public:

    // Constructors

    /**
     * @brief Default constructor for the mesh.
     * 
     */
    Mesh();

    /**
     * @brief Constructor for a new mesh.
     * 
     * Default values are for a 3 attributes: Pos Uv Normal; 
     * 
     * With layout: 3 float, 2 int, 3 float. 
     *
     * @param name Name of the mesh.
     * @param index Index of the component, in it's component list.
     * @param vertexData Contiguous list of floats for the vertex data.
     * @param indexData Contiguous list of ints for the index data.
     * @param attributeCount Number of attributes.
     * 
     * @param countsOfAttributes List containing the number of values each attribute has.
     * Example: `float float float | float float` = `3, 2`
     * 
     * @param typesOfAttributes List containing the types for each attribute's values.
     * Example: `Pos | UV | Normal` = `float, int, float`
     * 
     * @param indexOffset Offset for the starting position of the indexData.
     * @param vertexOffset Offset for the starting vertex in the indexData.
     */
    Mesh( 
        std::string name,
        unsigned int index,
        std::vector<float> vertexData,
        std::vector<int> indexData,
        int attributeCount = 3,
        std::vector<int> countsOfAttributes = std::vector<int>{3, 2, 3},
        std::vector<GLenum> typesOfAttributes = std::vector<GLenum>{ GL_FLOAT, GL_INT, GL_FLOAT },
        int indexOffset = 0,
        int vertexOffset = 0
    );
    
    /**
     * @brief Destructor for the mesh.
     */
    ~Mesh();


    // Initialisation

    /**
     * @brief Calculates the stride, and the cumulative stride for each attribute.
     * 
     * 
     * @param attributeCount Number of attributes.
     * 
     * @param countsOfAttributes List containing the number of values each attribute has. 
     * Example: `float float float | float float` = `3, 2`
     * 
     * 
     * @returns `std::vector<int>` - The offset stride for each attribute, where the final list value is the full stride.
     *
     * ```
     * Strides:
     * 0---3--5------8
     * Pos Uv Normal
     * float float float | float float | float float float
     * ```
     * 
     */
    std::vector< int > calculateStrides(
        int attributeCount,
        std::vector<int> countsOfAttributes
    );

    /**
     * @brief Binds the mesh's data into opengl buffers.
     * 
     * @param vertexData Contiguous list of floats for the vertex data.
     * @param indexData Contiguous list of ints for the index data.
     * @param attributeCount Number of attributes.
     * 
     * @param countsOfAttributes List containing the number of values each attribute has. 
     * Example: `float float float | float float` = `3, 2`
     * 
     * @param typesOfAttributes List containing the types for each attribute's values.
     * Example: `Pos | UV | Normal` = `float, int, float`
     * 
     * @param indexOffset Offset for the starting position of the indexData.
     * @param vertexOffset Offset for the starting vertex in the indexData.
     */
    void bind( 
        std::vector<float> vertexData,
        std::vector<int> indexData,
        int attributeCount = 3,
        std::vector<int> countsOfAttributes = std::vector<int>{3, 2, 3},
        std::vector<GLenum> typesOfAttributes = std::vector<GLenum>{ GL_FLOAT, GL_INT, GL_FLOAT },
        int indexOffset = 0,
        int vertexOffset = 0
    );
        
    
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
     * @brief Getter for the mode to render the mesh.
     * 
     * @returns `GLenum&` - Reference for the mode to render.
    */
    GLenum& getRenderMode();


    // Setters

    /** 
     * @brief Getter for the mode to render the mesh.
     * 
     * @param mode Mode to render the mesh: GL_POINTS, GL_LINES, GL_TRIANGLES.
    */
    void setRenderMode( GLenum mode );

};