#pragma once
#include <fmod_studio.hpp>
#include "Component/Component.h"
#include <Utility/Json.h>

namespace Engine 
{
    class AudioSource : public Component {
    public:
        AudioSource() = default;
        ~AudioSource();

        bool Load(const std::string& audioPath);
        void Unload();

        friend void to_json(json& j, const AudioSource& source)
        {
            j = json{ { "audioPath", source.m_EventPath } };
        }

        friend void from_json(const json& j, AudioSource& source)
        {
            const std::string path = j.value("audioPath", std::string{});
            if (!path.empty()) source.Load(path);
        }

    private:
        std::string m_EventPath;
        FMOD::Studio::EventInstance* m_EventInstance = nullptr;
    };
}