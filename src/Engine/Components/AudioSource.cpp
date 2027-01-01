#include "AudioSource.h"
#include "Modules/AudioModule.h"
#include "Component/ComponentRegistry.h"
#include <imgui.h>

namespace Engine
{
    REGISTER_COMPONENT(AudioSource);

    bool AudioSource::Load(const std::string& audioPath)
    {
        Unload();
        m_EventPath = audioPath;
        if (m_EventPath.empty()) return false;

        m_EventInstance = Engine::AudioModule::Get().CreateInstance(m_EventPath);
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

    void AudioSource::DrawInspectorFields()
    {
        ImGui::Text("Audio path");
    }

    std::string AudioSource::GetAudioPath() const
    {
        return m_EventPath;
    }
}