// Apart of the BORA Runtime Source which uses the TAOSU License
// Check LICENSE.md for more information regarding the BORA license.
#include "CPUInfo.h"

#include <cstring>
#ifdef _WIN64
#include <sysinfoapi.h>
#elif defined(__linux__)
#include <sys/utsname.h>
#endif

const char* CPUInfo::getArchitectureSuffix()
{
#ifdef _WIN64
    if (sysInfo.wProcessorArchitecture == 0)
    {
        GetNativeSystemInfo(&sysInfo);
    }

    switch (sysInfo.wProcessorArchitecture)
    {
    case PROCESSOR_ARCHITECTURE_AMD64:
        return "x64";
    case PROCESSOR_ARCHITECTURE_ARM64:
        return "arm64";
    default:
        return ""; // unknown
    }
#elif defined(__linux__)
    utsname info{};
    if (uname(&info) != 0)
    {
        return "";
    }

    if (std::strcmp(info.machine, "x86_64") == 0 || std::strcmp(info.machine, "amd64") == 0)
    {
        return "x64";
    }
    if (std::strcmp(info.machine, "aarch64") == 0 || std::strcmp(info.machine, "arm64") == 0)
    {
        return "arm64";
    }
    return "";
#else
    return "";
#endif
}

const wchar_t* CPUInfo::getArchitectureSuffixW()
{
#ifdef _WIN64
    if (sysInfo.wProcessorArchitecture == 0)
    {
        GetNativeSystemInfo(&sysInfo);
    }

    switch (sysInfo.wProcessorArchitecture)
    {
    case PROCESSOR_ARCHITECTURE_AMD64:
        return L"x64";
    case PROCESSOR_ARCHITECTURE_ARM64:
        return L"arm64";
    default:
        return L""; // unknown
    }
#elif defined(__linux__)
    utsname info{};
    if (uname(&info) != 0)
    {
        return L"";
    }

    if (std::strcmp(info.machine, "x86_64") == 0 || std::strcmp(info.machine, "amd64") == 0)
    {
        return L"x64";
    }
    if (std::strcmp(info.machine, "aarch64") == 0 || std::strcmp(info.machine, "arm64") == 0)
    {
        return L"arm64";
    }
    return L"";
#else
    return L"";
#endif
}
