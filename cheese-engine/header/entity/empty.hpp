#pragma once

#include "entity/base_entity.hpp"


/**
 * @brief An empty entity with no components
 */
class Empty : public Entity{

public:

    /**
     * @brief Default constructor for a new empty.
     */
    Empty() = default;

    /**
     * @brief Deconstructor for the empty.
     */
    ~Empty() = default;

};