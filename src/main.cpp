#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main(){
    cout<<"Hellooo I'm CP-Lang-Compiler"<<endl;

    //fileinput
    ifstream file("examples/example.cp");
    string str; 
    string file_content
    while (getline(file, str))
    {
        file_content += str;
        file_content.push_back('\n');
    }
    //lexer 




    //parser



    //AST-semantic check



    //LLVM integration




    //Optimization calls




    //Code Generation Logic


    return 0;
}