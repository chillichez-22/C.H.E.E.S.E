Standards.md

# Coding

## Naming Conventions

#### Files

All `files` will be snake_case with lowercase letters with _ to separate new words.
Absolutely no spaces are to be used in naming of any file.

main.cpp
<br>new_file.hpp
<br>text_for_something.txt
<br>new_file_2.md

Excluding files needed for the documentation, EDD, TDD(s), generated doxygen API. And other files that must have specific names, such as: "CMakeList.txt", "README.md", "LICENSE.txt".

#### Classes & Structs 

All `classes` and `structs` will be PascalCase where each new word is a capital letter with no word delimiter.
<br>Note: Only class, and struct __Names, not variables__ 

class Vector
<br>struct MyNewStruct
<br>class LevelDataChunk

#### Enums

All `enums` will be PascalCase where each new word is a capital letter with no word delimiter. 
<br>And every enum item will be UPPER_CASE separated by an underscore "_" delimiter. ( Since they are constant variables )

enum LevelSelection { 
    PLATFORMER, 
    SPACE, 
    SURVIVAL_CRAFTING 
}

#### Const 

Every `const` will be UPPER_CASE separated by an underscore "_" delimiter.

const object* WINDOW
<br> const float MATH_PI
<br> const uint VERSION_ID

#### Methods & Variables & Everything else

Everything else will be camelCase where the first word has no capital letter at the start, but every following word has a capital start, with no word delimiter. 

All private member variables will start with "m_" to denote that it is a member. 
However public ones may have exceptions, such as a Vector where it can use `Vector.x`, `Vector.y`, etc... 
<br>But this does not mean every member variable should be public. Ideally everything should be private, with exceptions.

int add();
<br>float subtractAllVectors();
<br>bool isCollidingWithSomething();

int myInt;
<br>float widthOfLine;
<br>Vector2 screenSpaceCoord;

int Class.m_name;
<br> float Vector2.x
<br> Matrix Class->m_projectionMatrix;

<br>

# Documentation

## In the Codebase

This relates to header file doxygen, code comments made throughout the codebase

Doxygen will be used primarily for code documentation of function, classes; starting with "/\*\*" and ending with "\*/". Variables start with "/**<" and end with "\*/>".
Code comments will use default c++ comments structure.

#### Code comments
```

// Code comment general descriptions

// Multi line comments 
// for longer description

```

Comments should not be written on every line of code. 

Comments explaining *what* is done should *preferably* not be written on any selection statement or loop ( if, case, while, do.... ). 
If this is the case then code structure would need to change to make it more obvious, as to, what is happening. 

Code should not be intentionally vague, or devoid of comments, but should be read first and explain itself within its own structure. Only afterwards comments are to be added, where clarity is *lacking*.

#### Code Documentation

Following the same rules and logic as the Code Comments, the code documentation should explain *what* is done in the `@brief`, and *how* in the `@details`.

Keep the brief short and to-the-point as it is the first description shown in the IDE's descriptor. 
<br>Use the details to explain generally how code works, and why it has been written in that way.

```

// Class, Struct, Function....  documentation

/**
* @brief For brief one line descriptions
* 
* @details For longer multi line 
* descriptions of the code
* 
* @param [Parameter] To describe the inputted parameter
* 
* @returns To describe the return case ( not needed if void )
* 
* @examples To give multi-line code snippets giving brief examples of
* how to use the code including parameters and returns
*/ 


// Variable documentation is used with the same style of doxygen comments with an arrow afterwards

int var; /**< Single line descriptions */

int var; //!< Detailed description of the member
         //!< using more than one line

```

## (EDD) Engine Design Document 




## (TDD) Technical Design Document(s)

These are the technical design documents for the project, where the solutions will be documented for a relevant sub-system.


It covers the design, structure and architecture of a sub-system, explaining: 
-    *what* a problem is.
-    *how* the problem was over come;.
-    *why* we chose that way to over come it;
-    and the downsides to choosing that way. 

<br>It does not cover:
-    *code* written.
-    *who* will use the goal/problem.
-    *when* the goal/problem should be used.


<br>It should explain steps to solve the problem / achieve the goal but not the code to solve the solution. As it is a blueprint / reference to implement a specific sub-system.
<br>It will be up to date, and will not go over the process of ideas, and how they came to form the problem / goal. 

It wont be a running commentary of: 
<br>&emsp;"We did X, but thought it was slower, so now were doing Y." 
<br>&emsp;"But Y slows I, so J needed to change......"
<br>This is what the [(ADR) Architectural Design Record]( #adr-architectural-design-records ) is for.



## (ADR) Architectural Design Record(s)

These are logs of design decisions made over the course of the project.


They are sequential logs going over the design process, where each log holds one feature to implement.

Newer logs may supersede older ones, in that case the older log's status changes from "Accepted" to "Superseded" with the name ( **not the reason why** ) it was superseded by.
<br>And in the newer log, state that it supersedes the older one.
