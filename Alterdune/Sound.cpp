#include "Sound.h"
#include <iostream>
#include <Windows.h>   
#include <mmsystem.h>  

#pragma comment(lib, "winmm.lib")

std::string Sound::_currentTrack = "";

void Sound::play(std::string filename) {
    if (_currentTrack == filename) return;

    // 1. On arrête la musique précédente
    stop();

    // 2. On prépare la commande
    std::string path = "music/" + filename;
    std::string command = "open \"" + path + "\" type mpegvideo alias bgm";

    // c_str() convertit le string C++ en string C pour Windows
    mciSendStringA(command.c_str(), NULL, 0, NULL);

    // 3. On joue en boucle (repeat)
    mciSendStringA("play bgm repeat", NULL, 0, NULL);

    _currentTrack = filename;
}

void Sound::stop() {
    mciSendStringA("close bgm", NULL, 0, NULL);
    _currentTrack = "";
}