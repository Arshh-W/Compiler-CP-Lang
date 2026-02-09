#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "lexer/lexer.cpp"
using namespace std;
int main(){
    cout << "Hellooo I'm CP-Lang-Compiler" << endl;

    // 1. File Input
    ifstream file("examples/example.cp");
    if (!file.is_open()) {
        cerr << "Error: File not found" << endl;
        return 1;
    }
    string str; 
    string file_content;
    while (getline(file, str)) {
        file_content += str;
        file_content.push_back('\n');
    }
    file.close();
    cout << "\n--- Starting Lexical Analysis ---\n" << endl;
     //test to check if lexer is working fine
    Lexer lexer(file_content);
    vector<Token> tokens;

    while (true) {
        Token token = lexer.scanToken();
        tokens.push_back(token);
        lexer.printToken(token);

        if (token.type == Token::Type::END_OF_FILE) {
            break;
        }
    }

    cout << "\n--- Lexical Analysis Complete. Total Tokens: " << tokens.size() << " ---\n" << endl;



    //parser



    //AST-semantic check



    //LLVM integration




    //Optimization calls




    //Code Generation Logic


    return 0;
}