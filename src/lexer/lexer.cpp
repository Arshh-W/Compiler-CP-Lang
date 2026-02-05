#include <iostream>
#include <string>
#include <map>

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
class Lexer {
public:
    Lexer(std::string_view source);
    Token scanToken();

private:
    // Helper functions 
    char advance(){
        return source[current++];
    }
    bool isAtEnd(){
        return current>=source.length();
    }
    char peek(){
        if(isAtEnd()){
            return '\0';
        }
        else{
        return source[current];
        }
    }
    char peekNext(){
        return source[current+1];
    }
    bool match(char expected){
        if(isAtEnd){
            return false;
        }
        else if(peek()==expected)return true;
        else return false;
    }
    bool isAlphaNumeric(char c){
        if(c.isalnum())return true;
        else false;
    }
    Token identifier(){
        while(isAlphaNumeric(peek())||peek()=='_'){
            curr_token+=advance();
        }
        source.substr(start, current-start);
        //here I can do the map check logic to assign Token::type
    }
    Token number(){
        int num=0;
        while(peek().isdigit()){
            int num=num*10+ digit;
        }
        makeToken(IntLiteral);
    }
    void skipWhitespace(){
        while(peek()==' '){
            advance();
        }
    }
    Token makeToken(Token::Type type);
    // Data
    std::string_view source;
    size_t start;
    size_t current;
    int line;
    unordered_map<string_view, Token::Type> keywords;
};
   

