#include <iostream>
#include <string>

struct Token{//let's define all the token types
    enum class Type{
        //Structure
        EOF, Identifier, Constant,
        //Keywords
        
        //datatypes
        Keyword_Integer,
        Keyword_String,
        Keyword_List,
        Keyword_Dict,
        Keyword_Tupple,
        Keyword_Stack,
        Keyword_Queue,
        Keyword_Tree,
        Keyword_B_tree,
        Keyword_L_List_S,
        Keyword_L_List_D,
        Keyword_Graph,
        Keyword_Heap,
        //operators and punctuations
        Plus,
        Minus,
        Multiply,
        Divide,
        Modulo,
        
        Open_bracket,
        Closed_bracket,
        Curly_open,
        Curly_closed,
        Paren_open,
        Paren_closed,
        Semicolon,
        Colon,
        Comma,
        Arrow,
        //Literals
        IntLiteral,
        StringLiteral

    };
}
class Lexer{
    Lexer(std::string_view source) 
        : source(source), start(0), current(0), line(1) {
        initializeKeywords();
    }
    private:
    //gotta make functions for the lexer here now.
}

