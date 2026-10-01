#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <cctype>
#include <string_view>

struct Token{//let's define all the token types
    enum class Type{
        //Structure
        END_OF_FILE, Invalid, Identifier, Constant,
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
        Assign,
        Equal,
        NotEqual,
        Less,
        Greater,
        LessEqual,
        GreaterEqual,
        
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
    Type type;
    std::string_view lexeme;
    int line;
};

//To help while debugging 
inline std::string tokenTypeToString(Token::Type type) {
    switch(type) {
        // Structure
        case Token::Type::END_OF_FILE: return "END_OF_FILE";
        case Token::Type::Invalid: return "Invalid";
        case Token::Type::Identifier: return "Identifier";
        case Token::Type::Constant: return "Constant";
        
        // Keywords 1.) Datatypes
        case Token::Type::Keyword_Integer: return "Keyword_Integer";
        case Token::Type::Keyword_String: return "Keyword_String";
        case Token::Type::Keyword_List: return "Keyword_List";
        case Token::Type::Keyword_Dict: return "Keyword_Dict";
        case Token::Type::Keyword_Tupple: return "Keyword_Tupple";
        case Token::Type::Keyword_Stack: return "Keyword_Stack";
        case Token::Type::Keyword_Queue: return "Keyword_Queue";
        case Token::Type::Keyword_Tree: return "Keyword_Tree";
        case Token::Type::Keyword_B_tree: return "Keyword_B_tree";
        case Token::Type::Keyword_L_List_S: return "Keyword_L_List_S";
        case Token::Type::Keyword_L_List_D: return "Keyword_L_List_D";
        case Token::Type::Keyword_Graph: return "Keyword_Graph";
        case Token::Type::Keyword_Heap: return "Keyword_Heap";
        
        // 2.) Operators and Punctuation
        case Token::Type::Plus: return "Plus";
        case Token::Type::Minus: return "Minus";
        case Token::Type::Multiply: return "Multiply";
        case Token::Type::Divide: return "Divide";
        case Token::Type::Modulo: return "Modulo";
        case Token::Type::Assign: return "Assign";
        case Token::Type::Equal: return "Equal";
        case Token::Type::NotEqual: return "NotEqual";
        case Token::Type::Less: return "Less";
        case Token::Type::Greater: return "Greater";
        case Token::Type::LessEqual: return "LessEqual";
        case Token::Type::GreaterEqual: return "GreaterEqual";
        case Token::Type::Open_bracket: return "Open_bracket";
        case Token::Type::Closed_bracket: return "Closed_bracket";
        case Token::Type::Curly_open: return "Curly_open";
        case Token::Type::Curly_closed: return "Curly_closed";
        case Token::Type::Paren_open: return "Paren_open";
        case Token::Type::Paren_closed: return "Paren_closed";
        case Token::Type::Semicolon: return "Semicolon";
        case Token::Type::Colon: return "Colon";
        case Token::Type::Comma: return "Comma";
        case Token::Type::Arrow: return "Arrow";
        
        // 3.) Literals
        case Token::Type::IntLiteral: return "IntLiteral";
        case Token::Type::StringLiteral: return "StringLiteral";
        
        default: return "Unknown";
    }
}

class Lexer {
public:
    Lexer(std::string_view source);
    Token scanToken(){
        //first let's skip any whitespace
        skipWhitespace();
        start=current;
        //check if we are at the end of the source
        if(isAtEnd()){
            return makeToken(Token::Type::END_OF_FILE);
    }

        char c=advance();
        //getting an identifier or a keyword
        if(std::isalpha(static_cast<unsigned char>(c))||c=='_'){
            return identifier();
        }
        //getting a number idenfifier   
        else if(std::isdigit(static_cast<unsigned char>(c))){
            return number();
        }
        //getting a string literal
        else if(c == '"'){
            return string('"');
        }
        else if(c == '\''){
            return string('\'');
        }
        //other possible tokens managed with a switch case
        else{
            switch(c){
                case '+': return makeToken(Token::Type::Plus);
                case '*': return makeToken(Token::Type::Multiply);
                case '/': return makeToken(Token::Type::Divide);
                case '%': return makeToken(Token::Type::Modulo);
                case '(': return makeToken(Token::Type::Paren_open);
                case ')': return makeToken(Token::Type::Paren_closed);
                case '{': return makeToken(Token::Type::Curly_open);
                case '}': return makeToken(Token::Type::Curly_closed);
                case '[': return makeToken(Token::Type::Open_bracket);
                case ']': return makeToken(Token::Type::Closed_bracket);
                case ';': return makeToken(Token::Type::Semicolon);
                case ':': return makeToken(Token::Type::Colon);
                case ',': return makeToken(Token::Type::Comma);
                case '-':
                    if(match('>')){
                        return makeToken(Token::Type::Arrow);// looking for -> token
                    }
                    else{
                        return makeToken(Token::Type::Minus);//else it's a noral minus token
                    }
                case '=':
                    if(match('=')){
                        return makeToken(Token::Type::Equal);
                    }
                    else{
                        return makeToken(Token::Type::Assign);
                    }
                case '<':
                    if(match('=')){
                        return makeToken(Token::Type::LessEqual);
                    }
                    else{
                        return makeToken(Token::Type::Less);
                    }
                case '>':
                    if(match('=')){
                        return makeToken(Token::Type::GreaterEqual);
                    }
                    else{
                        return makeToken(Token::Type::Greater);
                    }
                case '!':
                    if(match('=')){
                        return makeToken(Token::Type::NotEqual);
                    }
                    else{
                        std::cerr<<"Unexpected character: "<<"!"<<" at line "<<line<<std::endl;
                        return makeToken(Token::Type::Invalid);
                    }
                default:
                    std::cerr<<"Unexpected character: "<<c<<" at line "<<line<<std::endl;
                    return makeToken(Token::Type::Invalid);
            }
        }
    }
    
    // printing to help in debugging for now, I'll remove this later
    void printToken(const Token& token) const {
        std::cout << "[Line " << token.line << "] " 
                  << tokenTypeToString(token.type) << " : \"" 
                  << token.lexeme << "\"" << std::endl;
    }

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
        if (current + 1 >= source.length()) {
            return '\0';
        }
        return source[current+1];
    }
    bool match(char expected){
        if(isAtEnd()){
            return false;
        }
        else if(peek()==expected){
            current++;
            return true;
        }
        else return false;
    }
    bool isAlphaNumeric(char c){
        return std::isalnum(static_cast<unsigned char>(c));
    }
    bool isDigit(char c){
        return std::isdigit(static_cast<unsigned char>(c));
    }
    Token identifier(){
        while(isAlphaNumeric(peek())||peek()=='_'){
            advance();
        }
        std::string current_token(source.substr(start, current-start));
        
        auto it=keywords.find(current_token);
        if(it!=keywords.end()){
            return makeToken(it->second);//it's Keyword_.... something
        }
        return makeToken(Token::Type::Identifier);
    }
    Token number(){
        while(isDigit(peek())) { 
            advance(); 
        }
        return makeToken(Token::Type::IntLiteral);
    }
    Token string(){
        // The opening quote was already consumed
        return string_impl();
    }
    Token string(char quote){
        // The opening quote was already consumed by scanToken
        while(peek() != quote && !isAtEnd()) {
            if(peek() == '\\') {
                advance(); // Skip the backslash
                if(!isAtEnd()) {
                    advance(); // Skip the escaped character
                }
            } else {
                if(peek() == '\n') {
                    line++;
                }
                advance();
            }
        }
        
        if(isAtEnd()){
            std::cerr << "Unterminated string at line " << line << std::endl;
            return makeToken(Token::Type::END_OF_FILE);
        }
        
        advance(); // Consume the closing quote
        return makeToken(Token::Type::StringLiteral);
    }
    Token string_impl(){
        // This is not used anymore, kept for compatibility
        char quote = '"';
        while(peek() != quote && !isAtEnd()) {
            if(peek() == '\\') {
                advance();
                if(!isAtEnd()) {
                    advance();
                }
            } else {
                if(peek() == '\n') {
                    line++;
                }
                advance();
            }
        }
        
        if(isAtEnd()){
            std::cerr << "Unterminated string at line " << line << std::endl;
            return makeToken(Token::Type::END_OF_FILE);
        }
        
        advance();
        return makeToken(Token::Type::StringLiteral);
    }
    void skipWhitespace(){
        while(true){
            if(peek()==' '||peek()=='\t'||peek()=='\r'||peek()=='\n'){
                if(peek()=='\n'){
                    line++;
                }
                advance();
            }
            else if(peek()=='/' && peekNext()=='/'){
                while(peek()!='\n' && !isAtEnd()){
                    advance();
                }
            }
            else{
                break;
            }
        }
    }
    Token makeToken(Token::Type type){
        return Token{type, source.substr(start, current - start), line}; 
    }
    // Data
    std::string_view source;
    size_t start;
    size_t current;
    int line;
    std::unordered_map<std::string, Token::Type> keywords;
};

Lexer::Lexer(std::string_view source) 
    : source(source), start(0), current(0), line(1) {
    keywords = {
        {"integer", Token::Type::Keyword_Integer},
        {"string", Token::Type::Keyword_String},
        {"list", Token::Type::Keyword_List},
        {"dict", Token::Type::Keyword_Dict},
        {"tupple", Token::Type::Keyword_Tupple},
        {"stack", Token::Type::Keyword_Stack},
        {"queue", Token::Type::Keyword_Queue},
        {"tree", Token::Type::Keyword_Tree},
        {"b_tree", Token::Type::Keyword_B_tree},
        {"l_list_s", Token::Type::Keyword_L_List_S},
        {"l_list_d", Token::Type::Keyword_L_List_D},
        {"graph", Token::Type::Keyword_Graph},
        {"heap", Token::Type::Keyword_Heap}
    };
}
   

