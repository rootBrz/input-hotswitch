// The part of the xNVSE plugin API this plugin uses. The interfaces go on after the last member here.
#pragma once

#include <cstdint>

class SCRIPT_FUNCTION;

typedef uint32_t PluginHandle;

enum {
    kInterface_Messaging = 2,
};

struct NVSEInterface {
    uint32_t nvseVersion;
    uint32_t runtimeVersion;
    uint32_t editorVersion;
    uint32_t isEditor;
    bool (*RegisterCommand)(SCRIPT_FUNCTION* info);
    void (*SetOpcodeBase)(uint32_t opcode);
    void* (*QueryInterface)(uint32_t id);
    PluginHandle (*GetPluginHandle)(void);
};

struct NVSEMessagingInterface {
    struct Message {
        const char* sender;
        uint32_t type;
        uint32_t dataLen;
        void* data;
    };
    typedef void (*EventCallback)(Message* msg);

    enum {
        kMessage_MainGameLoop = 20,
    };

    uint32_t version;
    bool (*RegisterListener)(PluginHandle listener, const char* sender, EventCallback handler);
};

struct PluginInfo {
    enum { kInfoVersion = 1 };

    uint32_t infoVersion;
    const char* name;
    uint32_t version;
};
