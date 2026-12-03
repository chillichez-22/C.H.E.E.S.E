
## File-System

### World data ( .world )

World data is stored in `.world` files. In a JSON-like data structure.

They store a list of objects.
These objects have a name, transform, and filepaths to there components. Such as a `.mesh`, `.mat`, `.glsl`, `.tga` files-paths.

This was done to easily change the object in the scene file, without having to hardcode values.


This could later be expanded to hold prefab data, where only a name, transform and a `.prefab` file is given.
This would help have instanced objects, and similar objects in general, not having to write the same data over, and over again.
<br>


### Mesh data ( .mesh )

Mesh data is stored in `.mesh` files. In a binary data structure.

They would be broken down into different sections. These would be:

- Header  
- Reading
- Groups 
  - Vertex 
  - Index
- Footer

The header section would store metadata about the mesh.

The reading section would store data about the layout of a span of data one stride wide.
<br>It would store variables on the composition of the span and how it should be read.

The group section specifies a group of sections, so more than one object can be stored in a mesh.

The vertex section would store a structure of arrays of floats for the individual attributes of the vertex data. 
<br>The index section would store a contiguous list of integers for the index positions . 

The footer section would store data about integrity, such as a signature and check-sums.


This could be expanded to convert filetypes such as `.stl` `.obj` `.fbx`
<br>


### Material data ( .mat )

Material data is stored in `.mat` files, in a JSON-like data structure.

They may be split into different sections:

- Header
- Body
- Footer


The header would store metadata about a material.

The body section would store the main data about a material.
<br>It stores values on how the material should be coloured and shaded, such as albedo colour, specular intensity, fresnel power.
<br>They also store file-paths to textures. This are used to store contiguous-square ( aspect ratio of 1:1 ) data.
<br>They must also store a filepath to a shader to render the material onto the mesh.

The footer section would store data about integrity, such as a signature and check-sums.
<br>


### Texture data 

Texture data is stored as various file types, for now only `.tga` `.png` files in binary or hex ( depending on the filetype ).

Most ( if not all image files ) store data in 3 primary sections. These are:

- Header
- Image / Data Maps
- ( Extension Area )
- Footer


The header section would hold metadata about the image, like its image type, image resolution, colour resolution.

The Image / Data Maps section would hold the values of data at each channel. 

The Extension Area section holds additional metadata, "and pointers to auxiliary data", without changing the original tga file.
<br>It was made so supported software can get more info in same tga file, without having to import said data.

The footer section would store data specifying and extensions added to the file, and integrity; such as a signature and check-sums.


[TGA File Layout](http://tfc.duke.free.fr/coding/tga_specs.pdf)
<br>[PNG File Layout](https://www.libpng.org/pub/png/spec/1.2/PNG-Structure.html)
<br>


### Prefabs ( .prefab )

Prefab data is stored in `.prefab` files in JSON-like data structures.

They store set data on an entity, including paths to materials, meshes, other components.
<br>But it may lack a transform however, as it might be instanced.
<br>



## Entity-Component-System

The Entity Component System ( ECS ), is stored into 3 parts.

- One | Registry
- Many | Registers
- Many | Registrant


The Registry holds many Registers. It is also "split" into two parts: entity, and component. This was done so we can easily abstract them both separately, whilst keeping one registry.
<br>Registers hold data about one type.
<br>Registrants hold data referencing: a type for a register, and an index for a value in said register.

The scene has one registry that holds registers of every `Entity` type and every `Component` type. 
<br>Entities hold a vector of registrants, to components.


The retrieval of data is abstracted behind getters and setters in the registry, which is duplicated for both sections entity and component. ( For simplicity and ease of use ).

getEntity< Type >( index )
<br>getComponent< Type >( index )



### Technical 

As mentioned above, the `Registry` abstracts the getters and setters any data concerning the registry and the registers it hold.
<br>This was done because the back-end of the registry is more complicated that i would like it to be. But it means that the data manipulation is cleaner and simpler.


The registry and associated structs, classes, and functionality are split into to parts. Entity and component. This in effect is the same as making two registries, but we dont want that since it can become more tedious than it needs to be. The reason this done was so can easily abstract and decompose the data in two, so when the user wants an entity, it is distinct from an component. 
<br>Another reason, is because we only hold a certain amount of types as we pack a unsigned 32-bit int with multiple values and the type gets a smaller share, but this will be explained more in detail later. This means that when we split the entity and components we can get double the amount of types, with the same amount of data stored. At the cost of more setup and initial memory and double the layout, functions, and helper classes. Although the later points are actually helpful, as it can make the retrieval of data simpler, since it was abstracted.   


The registers store data for every type and child of `Entity` and `Component`.
<br>We then create two arrays to hold register pointers. These point to all of the previous registers, split between entity and component registers respectively.

To index these register pointers, we need to pre-define a mapping of types, to ints. We need two of these, one for the entity, and one for the component. 
<br>We do this using an enum : uint32. We will later explain why we use a unsigned int 32, but this is used to map a enum value, as an index in the register pointer array.
<br>An enum was chosen as we can use a recognisable names like: TRANSFORM and GRASS_SHADER, to hold ids instead of using magic or unrecognisable numbers.

However this approach leads us with a problem, if we get the register using an index, we dont know its type, since we just have an enum. This causes issues as we must define a type for a return. 
<br>We could use auto, but this is lazy and would require more overhead with statically casting every single component after retrieving. 
<br>We could also you switch and if statements, however this can get very slow as items at the bottom of the loop will take longer to reach.
<br>So we can use templated getters, and setters in our registry. 

However we still don't know the type, so we can pre-define conversions between the types to enums, and enums to types. 
<br>So for both the entity and component we declare two new empty templated structs. 
<br>This is a template of an unspecified class type.
<br>We then define this struct with a template parameter set to a specific type/child of `Entity` or `Component` respectively.
<br>And we define a constant expression with a type of the enum, and a set it to the enum's value. 
<br>This gets us a map for an `Entity` or `Component`, to an enum value.

We can then do this in reverse, by creates two more empty templated structs, with template parameter of the enum.
<br>Then define the struct with a template parameter set to the specific enum value.
<br>And create a variable which is an alias, made with `using`, to a corresponding type/child of `Entity` or `Component`.

So we now have a way of converting from an enum value stored in a `Registrant` to a type of `Register`.

The `Registrant` holds a packed unsigned 32bit integer. It is split into two parts: the type, and the index. 
<br>For now the split is 8bits for the type, with the rest 24bits going to the index. This allows use to define 255 different types, and have 16,777,215 indexes.
<br>We could double the amount of types to 511 (9Bits), but that would leave us with 8,388,607 (25Bits) indexes. We most likely will not be making above 255 unique types, but however may have more than 8 million indexes for a certain component/entity such as a transform.

This integer stores the enum of a component or entity type, at it's type value, thus why it was defined as uint32.
<br>We could use a uint64, but this requires 4 more bytes per object and we dont really need the extra types, or indexes.
<br>In the future we could store the type as a separate uint32, with the index being a uint32, for 64bits, 8 bytes. 
<br>But we wouldn't be able to use 6 bytes due to padding on the smaller value.


<br>
Example:

There are 4 defined type classes: `EntityOne`, `EntityTwo`, `ComponentOne`, `ComponentTwo`.
```c++
class EntityOne;
class EntityTwo; 

class ComponentOne; 
class ComponentTwo;
```

We then need to create `Registers` for each one in the `Registry`.
```c++
class Registry{

	Register< EntityOne > m_entity_entityOne;
	Register< EntityTwo > m_entity_entityTwo;

	Register< ComponentOne > m_component_componentOne;
	Register< ComponentTwo > m_component_componentTwo;

. . .
```

Then we add there pointers to the respective arrays.
```c++
. . .

	// `BaseRegister` is an abstract parent class for a every `Register<T>`

	std::array< BaseRegister*, 2 > m_entityPtrs = {		
		
		&m_entity_entityOne
		&m_entity_entityTwo
	} 

	std::array< BaseRegister*, 2 > m_componentPtrs = {
		
		&m_component_componentOne
		&m_component_componentTwo
	} 

}
```

We need to add the types into there respective `enum class`es.
```c++
enum class EntityType : uint32_t{

	ENTITY_ONE,
	ENTITY_TWO
};

enum class ComponentType : uint32_t{

	COMPONENT_ONE,
	COMPONENT_TWO
};
```

And then conversions for these `enum class`es to c++ types, and vice versa.
```c++

// Entity

template < typename Type >
struct EntityTypeToEnum;

template < EntityType Enum >
struct EnumToEntityType;

// Component

template < typename Type >
struct ComponentTypeToEnum;

template < ComponentType Enum >
struct EnumToComponentType;

. . .
```

We then add each type and bind them to the switcher ( one is shown here )
```c++
. . .

template<>
struct EntityTypeToEnum< EntityOne >{

    // Conversion from type->enum
    static constexpr EntityType value = EntityType::ENTITY_ONE;    
};

template<>
struct EnumToEntityType< EntityType::ENTITY_ONE >{

    // Conversion from enum->type
    using value = EntityOne;    
};
```



### Registry

The registry holds registers of every `Entity` and `Component` type we define. 
<br>The registers is pre-defined and a new register and pointer must be created for every type we define. 
<br>These are private, local to the registry, and not directly used.

The registry also holds two pointer arrays, one each for the `Entity` and `Component` respectively.
<br> These contain pointers to every `Entity` and `Component` type. This is how the registers are used.




### Register

Registers are templated structs, that act as wrappers around a vector.
They contain two vectors, one of `RegisterType` and one of `unsigned int`.

The `m_register` is the vector of `RegisterType` stores the `Entity`s or `Component`s ( based on the type ).
<br>The `m_freeSpaces` is the vector of `unsigned int` stores any free spaces ( indexes of the vector of `RegisterType` ); for when any value has been marked as removed.

We create the `m_freeSpaces` so we don't want to waste space having to allocate more data to hold more values, when other ones are marked as deleted.
<br>This does however cause issues when trying to access that index, as we will get a `nullptr`. Or if the data is overwritten, it will be wrong and cause objects to hold the wrong value, since their ( the object's ) index has not been updated, and does not know the data was replaced. 
<br> For now this issue will be avoided wherever possible, until we find a fix and better register design.


### Registrant

A Registrant is a wrapper around a `uint_32` or `unsigned long`.

It packs two things into a single variable: a type, an index. 
<br>The type in the form of an `enum : uint32` and indexes one of the `Registry`'s pointer arrays.
<br> The index index a value from a `Register` of the previously retrieved type.

The exact split may change, but for now it is at `8Bits|24Bits`


## Rendering 

The rendering happens on entities. These are loaded in from storage ( HDD, SSD, Disk ), as specified by world data and sent to the gpu. 
They are then drawn onto the screen using their data, materials, textures, and shaders stored in the gpu.
<br>


## Loading Entities & The World

World data holds pre-made lightweight objects containing a transform, and file paths to other components.

Depending, and as stated by the world data, entities are loaded dynamically.
These entities are loaded from storage using the file paths.

An Entity Manager builds the entities and stores temporarily in RAM.
They are then sent onto the gpu into VRAM, and cleared from RAM.
<br>


### Objects

Objects are pre-made lightweight containers held in the world data as raw data. 

They hold a raw transform, as a list of floats; used for positional, rotational, and scalar transformations.
They also hold file-paths to other raw components. These components specify functionality and allow entities to do more.

The main components for rendering are:
    
- Mesh          ( `.mesh` `.obj` )
- Material      ( `.mat` )
- Shader        ( `.fs` `.vs` `.glsl` )
- Texture(s)    ( `.tga` `.png` )
<br>


### Entity Manager

It handles loading and unloading of entities.
The Entity Manager compiles the object into entity by finding the relevant file paths, and loading in the data for associated components.
<br>


### Entity

Entities are in-game objects ( containers ) to store components. 
Components store data pertaining to one specific purpose, and can be added easily, to expand an entities functionality and complexity.

The main components for rendering are:

- Transform
- Mesh
- Material


The Transform holds data about the entity's position, rotation and scale.

The Mesh holds the vertices to be drawn onto the screen.

The Material holds data to colour, light, texture, the Mesh by. Along with a shader, to specify how it is drawn. 
<br>


### Mesh

Meshes are components that hold vertex data, and the values specifying how a 2d/3d object is created.

Meshes hold ids to buffers that stores data stored on the gpu.
They are initialised with the vertex data, along with vao, vbo, ebo, and other buffer objects; 
but do not store any data directly. 
<br>


### Materials

Materials are components that hold data on how to draw a mesh.
Materials hold data about colouring, lighting, texturing.

They also have a shader. This takes data from the material and actually renders it onto the screen.



