/////////////////////////////////////////////////////////////////////////////
// Name:        jbgolib.hpp
// Purpose:     C++ function import (load library)
// Author:      Jan Buchholz
// Created:     2026-11-27
// Last update: 2026-11-29
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <string>
#include <iostream>

#if defined(_WIN32)
    #include <windows.h>
    using LibHandle = HMODULE;
    #define LOAD_LIB(name) LoadLibraryA(name)
    #define GET_SYM(lib, name) GetProcAddress((HMODULE)lib, name)
    #define LIB_NAME "libiconset.dll"
#elif defined(__APPLE__)
    #include <dlfcn.h>
    using LibHandle = void*;
    #define LOAD_LIB(name) dlopen(name, RTLD_LAZY)
    #define GET_SYM(lib, name) dlsym(lib, name)
    #define LIB_NAME "libiconset.dylib"
#else
    #include <dlfcn.h>
    using LibHandle = void*;
    #define LOAD_LIB(name) dlopen(name, RTLD_LAZY)
    #define GET_SYM(lib, name) dlsym(lib, name)
    #define LIB_NAME "libiconset.so"
#endif

class GoLib {
public:
    using ImportIconSetFunc = char* (*)(char*);
    using FreeStringFunc = void (*)(char*);
    GoLib() = default;
    ~GoLib() = default; // ---Go shared libraries should not be unloaded---
    bool load(const char* name = LIB_NAME) {
#ifdef __APPLE__
        std::string fullPath = std::string("@executable_path/../Frameworks/") + name;
        handle = LOAD_LIB(fullPath.c_str());
#else
        handle = LOAD_LIB(name);
#endif
        if (!handle) {
            std::cerr << "Failed to load library: " << name << "\n";
            return false;
        }
        importIconSet = reinterpret_cast<ImportIconSetFunc>(
            GET_SYM(handle, "ImportIconSet")
        );
        freeString = reinterpret_cast<FreeStringFunc>(
            GET_SYM(handle, "FreeString")
        );
        if (!importIconSet) {
            std::cerr << "Failed to load function <ImportIconSet>!\n";
            return false;
        }
        if (!freeString) {
            std::cerr << "Failed to load function <FreeString>!\n";
            return false;
        }
        return true;
    }
    [[nodiscard]] std::string ImportIconSet(const std::string& path) const {
        if (!importIconSet) return {};
        char* raw = importIconSet(const_cast<char*>(path.c_str()));
        if (!raw) return {};
        std::string result(raw);
        freeString(raw);
        return result;
    }
private:
    LibHandle handle = nullptr;
    ImportIconSetFunc importIconSet = nullptr;
    FreeStringFunc freeString = nullptr;
};
