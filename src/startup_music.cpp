#include "../include/startup_music.h"

#include <iostream>
#include <stdexcept>
#include <string>

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <mmsystem.h>

#elif defined(__APPLE__)

#include <cerrno>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <mach-o/dyld.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#endif

namespace {

#ifdef _WIN32

constexpr wchar_t kAlias[] = L"startupMusic";

bool sendMciCommand(const std::wstring& command) {
    MCIERROR error = mciSendStringW(
        command.c_str(), nullptr, 0, nullptr
    );

    if (error == 0) return true;

    wchar_t errorText[128];

    if (mciGetErrorStringW(
        error, errorText, sizeof(errorText) / sizeof(wchar_t)
    )) {
        std::wcerr << L"MCI Error: " << errorText << std::endl;
    } else {
        std::wcerr << L"MCI Error code: " << error << std::endl;
    }

    return false;
}

#elif defined(__APPLE__)

#ifndef STARTUP_MUSIC_PLAYER
#define STARTUP_MUSIC_PLAYER "/usr/bin/afplay"
#endif

// Convert std::wstring (UTF-32 on macOS) to UTF-8.
// Does not use std::wstring_convert, which is deprecated since C++17.
std::string toUtf8(const std::wstring& text) {
    std::string out;
    out.reserve(text.size());

    for (wchar_t wc : text) {
        std::uint32_t c = static_cast<std::uint32_t>(wc);

        if (c < 0x80) {
            out += static_cast<char>(c);
        } else if (c < 0x800) {
            out += static_cast<char>(0xC0 | (c >> 6));
            out += static_cast<char>(0x80 | (c & 0x3F));
        } else if (c < 0x10000) {
            out += static_cast<char>(0xE0 | (c >> 12));
            out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (c & 0x3F));
        } else if (c <= 0x10FFFF) {
            out += static_cast<char>(0xF0 | (c >> 18));
            out += static_cast<char>(0x80 | ((c >> 12) & 0x3F));
            out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (c & 0x3F));
        } else {
            throw std::invalid_argument("code point out of range");
        }
    }

    return out;
}

// macOS only uses '/' as the path separator. A Windows-style path such as
// "assets\\music\\startup.mp3" is treated by macOS as ONE file name, which
// makes afplay fail with: AudioFileOpen failed ('wht?').
std::string normalizeSeparators(std::string path) {
    for (char& c : path) {
        if (c == '\\') c = '/';
    }
    return path;
}

bool isRegularFile(const std::string& path) {
    struct stat info;
    return stat(path.c_str(), &info) == 0 && S_ISREG(info.st_mode)
        && access(path.c_str(), R_OK) == 0;
}

// Directory that contains the running executable ("" if unknown).
std::string executableDirectory() {
    std::uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);

    std::string buffer(size, '\0');
    if (_NSGetExecutablePath(&buffer[0], &size) != 0) {
        return "";
    }
    buffer.resize(std::char_traits<char>::length(buffer.c_str()));

    char resolved[4096];
    if (realpath(buffer.c_str(), resolved) != nullptr) {
        buffer = resolved;
    }

    std::string::size_type slash = buffer.find_last_of('/');
    return (slash == std::string::npos) ? "" : buffer.substr(0, slash);
}

// Find the music file. A relative path is tried against the current working
// directory first, then against the executable's folder and its parents, so the
// music still plays when the program is started from another directory
// (e.g. from an IDE, or from "build/").
// `tried` collects every candidate so the error message can show them.
std::string findMusicFile(const std::string& path, const std::string& exeDir,
                          std::string& tried) {
    std::string candidates[4];
    int count = 0;

    candidates[count++] = path;

    if (!path.empty() && path[0] != '/' && !exeDir.empty()) {
        candidates[count++] = exeDir + "/" + path;
        candidates[count++] = exeDir + "/../" + path;
        candidates[count++] = exeDir + "/../../" + path;
    }

    for (int i = 0; i < count; ++i) {
        tried += "  - " + candidates[i] + "\n";
        if (isRegularFile(candidates[i])) {
            return candidates[i];
        }
    }

    return "";
}

#endif

}

// Destructor
StartupMusic::~StartupMusic() {
    stop();
}

// Play music
bool StartupMusic::play(const std::wstring& filePath) {
#ifdef _WIN32

    if (opened_) {
        stop();
    }

    if (filePath.find(L'"') != std::wstring::npos) {
        std::wcerr << L"MP3 path cannot contain a quote character.\n";
        return false;
    }

    const std::wstring openCommand =
        L"open \"" + filePath + L"\" type mpegvideo alias " + kAlias;

    if (!sendMciCommand(openCommand)) {
        return false;
    }

    opened_ = true;

    if (!sendMciCommand(std::wstring(L"play ") + kAlias + L" repeat")) {
        stop();
        return false;
    }

    return true;

#elif defined(__APPLE__)

    // Stop previous music if it is playing.
    stop();

    std::string utf8Path;

    try {
        utf8Path = normalizeSeparators(toUtf8(filePath));
    } catch (const std::exception& e) {
        std::cerr << "Invalid music path: " << e.what() << '\n';
        return false;
    }

    // Resolve the file BEFORE launching afplay, so a wrong path is reported
    // clearly instead of afplay's cryptic "AudioFileOpen failed ('wht?')".
    std::string tried;
    const std::string musicFile = findMusicFile(utf8Path, executableDirectory(), tried);

    if (musicFile.empty()) {
        std::cerr << "Music file not found. Tried:\n" << tried;
        return false;
    }

    if (access(STARTUP_MUSIC_PLAYER, X_OK) != 0) {
        std::cerr << "Cannot run " << STARTUP_MUSIC_PLAYER << ".\n";
        return false;
    }

    // Create a child process.
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return false;
    }

    if (pid == 0) {
        // Child: become leader of its own process group so stop() can kill
        // both the loop shell and the afplay it spawns.
        setpgid(0, 0);

        // Child process: keep afplay's messages off the application's screen.
        int devNull = open("/dev/null", O_WRONLY);
        if (devNull >= 0) {
            dup2(devNull, STDOUT_FILENO);
            dup2(devNull, STDERR_FILENO);
            close(devNull);
        }

        // Loop forever: replay when afplay finishes. Stop looping if the
        // application is gone ($PPID dead) or afplay fails (bad file).
        execl(
            "/bin/sh",
            "sh",
            "-c",
            "while kill -0 \"$PPID\" 2>/dev/null; do \"$1\" \"$2\" || exit 1; done",
            "sh",
            STARTUP_MUSIC_PLAYER,
            musicFile.c_str(),
            static_cast<char*>(nullptr)
        );

        // If exec fails, terminate the child process.
        _exit(127);
    }

    setpgid(pid, pid);   // ignore the result; the child also does it

    // Parent process: save child PID.
    processId_ = static_cast<long>(pid);

    // Give afplay a moment to start. If it has already exited (unreadable / invalid audio file,
    // exec failure), report it instead of silently pretending that music is playing.
    usleep(200000);
    int status = 0;
    if (waitpid(pid, &status, WNOHANG) == pid) {
        processId_ = -1;
        std::cerr << "afplay stopped immediately. The file may not be a valid audio file: "
                  << musicFile << '\n';
        return false;
    }

    return true;

#else

    (void)filePath;
    std::cerr << "StartupMusic is not supported on this OS.\n";
    return false;

#endif
}

// Stop music
void StartupMusic::stop() {

#ifdef _WIN32

    if (!opened_) {
        return;
    }

    sendMciCommand(std::wstring(L"stop ") + kAlias);
    sendMciCommand(std::wstring(L"close ") + kAlias);

    opened_ = false;

#elif defined(__APPLE__)

    if (processId_ <= 0) {
        return;
    }

    pid_t pid = static_cast<pid_t>(processId_);

    // Terminate afplay.
    kill(-pid, SIGTERM);
    if (kill(pid, SIGTERM) == -1 && errno != ESRCH) {
        perror("kill");
    }

    // Wait for the child process to terminate.
    int status;

    while (waitpid(pid, &status, 0) == -1) {
        if (errno == EINTR) {
            continue;
        }

        break;
    }

    processId_ = -1;

#endif
}