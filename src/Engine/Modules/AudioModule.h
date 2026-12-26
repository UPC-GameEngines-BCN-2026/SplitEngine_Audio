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

    private:
        static AudioModule* Instance;

        FMOD::Studio::System* m_System = NULL;
    };
}