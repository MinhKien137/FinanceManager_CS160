#pragma once

#include <string>

class StartupMusic {
public:
    StartupMusic() = default;
    ~StartupMusic();

    StartupMusic(const StartupMusic&) = delete;
    StartupMusic& operator=(const StartupMusic&) = delete;

    bool play(const std::wstring& filePath);
    void stop();

private:
    bool opened_ = false;
};
