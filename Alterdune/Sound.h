#pragma once
#include <string>
#include <windows.h> 

class Sound {
public:
    static void play(std::string filename);
    static void stop();

private:
    static std::string _currentTrack;
};