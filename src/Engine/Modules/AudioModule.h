#pragma once
#include "Module.h"
#include "fmod.hpp"
#include "fmod_studio.hpp"

namespace Engine {
    class AudioModule : public Module {
    public:
        static AudioModule& Get() { return *Instance; }

        AudioModule();
        ~AudioModule();
        bool Init() override;
        void Start() override;
        void Destroy() override;
        void Update(float dt) override;

        FMOD::Studio::EventInstance* CreateInstance(const std::string& path);

        void SetMasterVolume(float volume);
        void SetDopplerScale(float scale);

    private:
        static AudioModule* Instance;

        FMOD::Studio::System* m_System = NULL;
        std::unordered_map<std::string, FMOD::Studio::EventDescription*> m_Events;
    };
}