#include <iostream>

int main(int argc, char** argv){
    int i = 0;
    for (i = 0; i<argc; i++){
        std::cout << "argv[ " << argv[i] << " ] = " << argv[i] <<" \n";
    }
    return 0;
}