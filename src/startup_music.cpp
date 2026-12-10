#include "../include/startup_music.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <mmsystem.h>

#include <iostream>
#include <string>

namespace {
    constexpr wchar_t kAlias[] = L"startupMusic";

    bool sendMciCommand(const std::wstring& command) {
        MCIERROR error = mciSendStringW(command.c_str(), nullptr, 0, nullptr);
        if (error == 0) return true;

        wchar_t errorText[128];
        if(mciGetErrorStringW(error, errorText, sizeof(errorText) / sizeof(wchar_t))) {
            std::wcerr << L"MCI Error: " << errorText << std::endl;
        } else {
            std::wcerr << L"MCI Error code: " << error << std::endl;
        }

        return false;
    }
}

StartupMusic::~StartupMusic() {
    stop();
}

bool StartupMusic::play(const std::wstring& filePath) {
    if (opened_) {
        stop();
    }

    if (filePath.find(L'"') != std::wstring::npos) {
        std::wcerr << L"MP3 path cannot contain a quote character.\n";
        return false;
    }

    const std::wstring openCommand = L"open \"" + filePath + L"\" type mpegvideo alias " + kAlias;

    if (!sendMciCommand(openCommand)) {
        return false;
    }

    opened_ = true;

    if (!sendMciCommand(std::wstring(L"play ") + kAlias + L" repeat")) {
        stop();
        return false;
    }

    return true;
}

void StartupMusic::stop() {
    if (!opened_) {
        return;
    }

    sendMciCommand(std::wstring(L"stop ") + kAlias);
    sendMciCommand(std::wstring(L"close ") + kAlias);
    opened_ = false;
}
