#include "Input.h"
#include <iostream>
#include <limits>
int readInt(const char* prompt){
    int value;
    while(true){
        std::cout<<prompt;
        if(std::cin>>value){std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');return value;}
        std::cout<<"Please enter a valid integer.\n";
        std::cin.clear();std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }
}
Song readSong(){
    int id=readInt("Song ID: ");
    std::string title,artist;
    std::cout<<"Song title: ";std::getline(std::cin,title);
    std::cout<<"Artist: ";std::getline(std::cin,artist);
    return Song(id,title,artist);
}
