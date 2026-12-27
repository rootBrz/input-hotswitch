#include "support/log.hpp"

#include <cstdarg>

namespace {

FILE* gLog;

} // namespace

void OpenLog() {
    CreateDirectoryA("logs", nullptr);
    gLog = fopen("logs\\InputHotswitch.log", "w");
}

// wvsprintfA: MinGW's printf needs CRT start-up, which this DLL lacks.
void Log(const char* format, ...) {
    if (!gLog)
        return;
    char line[1024];
    va_list args;
    va_start(args, format);
    wvsprintfA(line, format, args);
    va_end(args);
    fputs(line, gLog);
    fflush(gLog);
}
