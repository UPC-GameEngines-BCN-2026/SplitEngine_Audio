#pragma once
#include <fmod_studio.hpp>
#include "Component/Component.h"
#include <Utility/Json.h>

namespace Engine 
{
    class AudioSource : public Component {
    public:
        AudioSource() { typeId = GetTypeId<AudioSource>(); }
        ~AudioSource();

        bool Load(const std::string& audioPath);
        void Unload();

        void DrawInspectorFields() override;

        std::string GetAudioPath() const;

    private:
        std::string m_EventPath;
        FMOD::Studio::EventInstance* m_EventInstance = nullptr;
    };

    inline void to_json(json& j, const AudioSource& source)
    {
        j = json{ { "audioPath", source.GetAudioPath()}};
    }

    inline void from_json(const json& j, AudioSource& source)
    {
        source.Load(j.value("audioPath", std::string{}));
    }
}