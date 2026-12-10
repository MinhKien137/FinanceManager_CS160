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
#ifdef _WIN32
    bool opened_ = false;
#elif defined(__APPLE__)
    long processId_ = -1;
#endif
};
