#include "AudioSource.h"
#include "Modules/AudioModule.h"
#include "Component/ComponentRegistry.h"

namespace Engine
{
    REGISTER_COMPONENT(AudioSource);

    bool AudioSource::Load(const std::string& audioPath)
    {
        Unload();
        m_EventInstance = Engine::AudioModule::Get().CreateInstance(audioPath);
        m_EventPath = audioPath;
        return m_EventInstance != nullptr;
    }

    AudioSource::~AudioSource()
    {
        Unload();
    }

    void AudioSource::Unload()
    {
        if (!m_EventInstance) return;

        m_EventInstance->stop(FMOD_STUDIO_STOP_IMMEDIATE);
        m_EventInstance->release();
        m_EventInstance = nullptr;
    }
}