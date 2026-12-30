
#include "world/registry.hpp"

Registry::Registry(){
    

    /* Brief explanation of below lambda function.
    
    [&] 
    - Captures a reference to the `Registry` scope.
    
    <std::size_t... compType> 
    
            - Packs the index sequence [ 0 -> Size of `AllComponentTypes`] into the lambda, and
              deduces the type. `...` specifies that any amount of args can be entered.
        

        ( std::index_sequence<compType...> ) 

            - Catches the sequence of numbers from 0 -> Size of `AllComponentTypes.


        ( createRegister< AllComponentTypes[compType] >(), ... );
         
            - Fold expression, function body to create the registers. `...` specifies to repeat 
              for each item in the index_sequence

    */

    
    // Creates new registers for each value in `ComponentType` & `AllComponentTypes`

    [&]<std::size_t... compType>( std::index_sequence< compType... > ){

        ( createRegister< AllComponentTypes[ compType ] >(), ... );
    
    // Creates an compile-time sequence of ints referencing each `ComponentType` enum value
    }( std::make_index_sequence< AllComponentTypes.size() >{} );


};

